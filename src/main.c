#include "KbdUtils.h"
#include "MidiUtils.h"

static const char *help = "Arguments:\n"
                          "  --keys - keys sending note or CC (control change), required\n"
                          "  --values - MIDI values assigned to keys (0-127), required\n"
                          "  --send-cc - send CC (control change) instead of note, default: false\n"
                          "  --client - MIDI client name default: kbd_midi\n"
                          "  --channel - MIDI channel (0-15), default: 0\n"
                          "  --velocity - velocity for Note ON or CC (0-127), default: 127\n"
                          "  --quit-if - quit if OUT port exists with partial name in list, default: 'kbd_midi'"
                          "  --test - test mode, shows key names and MIDI values they send\n"
                          "  --help - show this info\n\n"
                          "Examples, note quotes around spaces:\n"
                          "--keys '1, 2, q, w' --values 11,12,13,14 --channel 2\n"
                          "--keys 1,2 --values '11 , 12' --velocity 50\n"
                          "--keys 'space , tab' --values ' 11 , 12' --client my_midi_out --channel 0\n"
                          "--keys '~ , F2' --values '11,12' --skip-if 'synt, usb midi'\n";

int main(int argc, char *argv[]) {

  MidiOutClient moc = {0};
  moc.clientName = "kbd_midi";
  moc.showKeyPressed = 0;
  moc.velocity = 127;
  moc.sendCc = 0;
  char *keys = NULL;
  char *values = NULL;
  char *quitIf = "kbd_midi";
  if (argc < 3) {
    fprintf(stdout, "Usage: sudo %s\n%s", argv[0], help);
    return 1;
  }
  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "--test") == 0) {
      moc.showKeyPressed = 1;
    } else if (strcmp(argv[i], "--quit-if") == 0 && i + 1 < argc) {
      quitIf = argv[++i];
    } else if (strcmp(argv[i], "--keys") == 0 && i + 1 < argc) {
      keys = argv[++i];
      toUpperCase(keys); // map of keys to key codes has capital letters
    } else if (strcmp(argv[i], "--values") == 0 && i + 1 < argc) {
      values = argv[++i];
    } else if (strcmp(argv[i], "--client") == 0 && i + 1 < argc) {
      moc.clientName = argv[++i];
    } else if (strcmp(argv[i], "--velocity") == 0 && i + 1 < argc) {
      moc.velocity = atoi(argv[++i]);
      if (moc.velocity < 1 || moc.velocity > 127) {
        fprintf(stderr, "Invalid MIDI velocity: %s\n", argv[i++]);
        return 1;
      }
    } else if (strcmp(argv[i], "--channel") == 0 && i + 1 < argc) {
      moc.channel = atoi(argv[++i]);
      if (moc.channel < 0 || moc.channel > 15) {
        fprintf(stderr, "Invalid MIDI channel: %s\n", argv[i++]);
        return 1;
      }
    } else if (strcmp(argv[i], "--send-cc") == 0) {
      moc.sendCc = 1;
    } else if (strcmp(argv[i], "--help") == 0) {
      fprintf(stdout, "Usage: sudo %s\n%s", argv[0], help);
      return 0;
    } else {
      fprintf(stdout, "Unknown argument: %s\nFor help use: %s --help\n", argv[i], argv[0]);
      return 1;
    }
  }

  if (quitIf) {
    TokenArr clientsArr;
    int clientsCount;
    splitByDelim(&clientsArr, &clientsCount, quitIf, ',');
    for (int i = 0; i < clientsCount; i++) {
      if (checkInputClientExists(clientsArr[i])) {
        fprintf(stderr, "Quit because client already exists: %s\n", clientsArr[i]);
        return 0;
      }
    }
  }

  if (keys == NULL) {
    fprintf(stderr, "Missing --keys argument\n");
    fprintf(stdout, "Usage: sudo %s\n%s", argv[0], help);
    return 1;
  }

  if (values == NULL) {
    fprintf(stderr, "Missing --values argument\n");
    fprintf(stdout, "Usage: sudo %s\n%s", argv[0], help);
    return 1;
  }

  if (parseKbdMaping(&moc, keys, values) < 0) {
    fprintf(stderr, "Failed to parse --keys and --values\n");
    return 1;
  }
  printf("keyCount: %d, valCount: %d\n", moc.keyCount, moc.valCount);

  char *devicePath = findKeyboardDevice();
  if (devicePath == NULL) {
    fprintf(stderr, "No keyboard device found\n");
    return 101;
  }
  printf("Using keyboard device: %s\n", devicePath);

  int fd = open(devicePath, O_RDONLY);
  if (fd == -1) {
    fprintf(stderr, "Failed to open device: %s\n", devicePath);
    return 102;
  }

  for (int i = 0; i < moc.keyCount; i++) {
    printf("Key: %s, MIDI value: %d\n", moc.keyArr[i], moc.valArr[i]);
  }

  fprintf(stderr, "--velocity: %d\n", moc.velocity);
  fprintf(stderr, "--channel: %d\n", moc.channel);
  fprintf(stderr, "--send-cc: %d\n", moc.sendCc);
  
  if (!openMidiOutPort(&moc.seqHandle, &moc.portId, moc.clientName)) {
    fprintf(stderr, "Failed to create MIDI OUT port: %s\n", moc.clientName);
    return 103;
  }

  printf("Starting MIDI messages processing\n");

  while (1) {
    char byte1 = 0;
    char byte2 = 0;
    int result = readKbd(moc, &byte1, &byte2, fd);
    if (result == -1) {
      break; // ESC key or error
    }

    if (result == 1) {
      sendMidiEvent(moc, byte1, byte2);
    }
  }

  printf("Cleaning and closing...\n");
  close(fd);
  snd_seq_close(moc.seqHandle);

  return 0;
}
