

#include "KbdApp.h"
#include "KbdUtils.h"
#include "MidiUtils.h"

static int gKbdRun = 1;
static int gKbdFd = -1;

static const char *gHelpStr = "You must be admin or belong to group 'Input'.\n"
                              "App. creates MIDI OUT port and sends MIDI command when\n"
                              "typing key is pressed or released\n"
                              "when key is released velocity is 0\n"
                              "Arguments:\n"
                              "  --keys - list of key names to send note, required\n"
                              "  --values - list of MIDI values assigned to keys (0-127), required\n"
                              "  --send-cc - send CC (control change) instead of note, default: false\n"
                              "  --client - MIDI client name default: kbd_midi\n"
                              "  --channel - MIDI channel (0-15), default: 0\n"
                              "  --velocity - MIDI velocity when pressed (1-127), default: 127\n"
                              "  --test - test mode, print key name and MIDI value\n"
                              "  --help - show this info\n\n"
                              "Examples, note quotes around spaces:\n"
                              "--keys '1, 2, q, w' --values 11,12,13,14 --channel 2\n"
                              "--keys 1,2 --values '11 , 12' --velocity 50\n"
                              "--keys 'space , tab' --values ' 11 , 12' --client my_midi --channel 0\n"
                              "--keys '~ , F2' --values '11,12' --send-cc\n";

static int checkInput(int argc, char *argv[]) {
  // returns zero on success
  gMoc.clientName = "kbd_midi";
  gMoc.showKeyPressed = 0;
  gMoc.velocity = 127;
  gMoc.sendCc = 0;
  char *keys = NULL;
  char *values = NULL;
  if (argc < 3) {
    fprintf(stderr, "%s", gHelpStr);
    return 1;
  }
  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "--test") == 0) {
      gMoc.showKeyPressed = 1;
    } else if (strcmp(argv[i], "--keys") == 0 && i + 1 < argc) {
      keys = argv[++i];
      toUpperCase(keys); // map of keys to key codes has capital letters
    } else if (strcmp(argv[i], "--values") == 0 && i + 1 < argc) {
      values = argv[++i];
    } else if (strcmp(argv[i], "--client") == 0 && i + 1 < argc) {
      gMoc.clientName = argv[++i];
    } else if (strcmp(argv[i], "--velocity") == 0 && i + 1 < argc) {
      gMoc.velocity = atoi(argv[++i]);
      if (gMoc.velocity < 1 || gMoc.velocity > 127) {
        fprintf(stderr, "Invalid MIDI velocity: %s\n", argv[i++]);
        return 1;
      }
    } else if (strcmp(argv[i], "--channel") == 0 && i + 1 < argc) {
      gMoc.channel = atoi(argv[++i]);
      if (gMoc.channel < 0 || gMoc.channel > 15) {
        fprintf(stderr, "Invalid MIDI channel: %s\n", argv[i++]);
        return 1;
      }
    } else if (strcmp(argv[i], "--send-cc") == 0) {
      gMoc.sendCc = 1;
    } else if (strcmp(argv[i], "--help") == 0) {
      fprintf(stderr, "%s", gHelpStr);
      return 1;
    } else {
      fprintf(stderr, "Unknown argument: %s\nFor help use: %s --help\n", argv[i], argv[0]);
      return 1;
    }
  }

  if (checkInputClientExists(gMoc.clientName)) {
    fprintf(stderr, "Quit because client already exists: %s\n", gMoc.clientName);
    return 1;
  }

  if (keys == NULL) {
    fprintf(stderr, "Missing --keys argument\n");
    fprintf(stderr, "%s", gHelpStr);
    return 1;
  }

  if (values == NULL) {
    fprintf(stderr, "Missing --values argument\n");
    fprintf(stderr, "%s", gHelpStr);
    return 1;
  }

  if (parseKbdMaping(&gMoc, keys, values) < 0) {
    fprintf(stderr, "Failed to parse --keys and --values\n");
    return 1;
  }

  for (int i = 0; i < gMoc.keyCount; i++) {
    fprintf(stderr, "Key: %s, MIDI value: %d\n", gMoc.keyArr[i], gMoc.valArr[i]);
  }

  fprintf(stderr, "--velocity: %d\n", gMoc.velocity);
  fprintf(stderr, "--channel: %d\n", gMoc.channel);
  fprintf(stderr, "--send-cc: %d\n", gMoc.sendCc);

  return 0;
}

static int openKbd(int *fd) {
  // returns zero on success

  const char *devicePath = findKeyboardDevice();
  if (devicePath == NULL) {
    fprintf(stderr, "No keyboard device found\n");
    return 1;
  }

  *fd = open(devicePath, O_RDONLY);
  if (*fd == -1) {
    fprintf(stderr, "Failed to open device: %s\n", devicePath);
    return 1;
  }
  return 0;
}

void stopKbd(int *fd, MidiOutClient *moc) {
  if (*fd > 0) {
    close(*fd);
  }
  snd_seq_close(moc->seqHandle);
  exit(0);
}

int main(int argc, char *argv[]) {

  MidiOutClient moc = {0}; // struct to keep MIDI client
  int fd;                  // kbd file descriptor
  int err = 0;
  if ((err = checkInput(argc, argv, &moc)) != 0) {
    return err;
  }

  if ((err = openKbd(&gKbdFd)) != 0) {
    return err;
  }

  if (!openMidiOutPort(&moc.seqHandle, &moc.portId, moc.clientName)) {
    fprintf(stderr, "Failed to create MIDI OUT port: %s\n", gMoc.clientName);
    return 103;
  }

  char byte1 = 0;
  char byte2 = 0;

  while (gKbdRun) {
    int result = readKbd(gMoc, &byte1, &byte2, gKbdFd);
    if (result == -1) {
      break; // ESC key or error
    }

    if (result == 1) {
      sendMidiEvent(moc, byte1, byte2);
    }
  }

  stopKbd(&fd, &moc);
  return 0;
}
/*
typedef struct {
  char* keys;
  char* values;
  int result;  
} kbdStartArgs;

void *kbdWorker(void *arg) {
KbdStartArgs *argPtr = (KbdStartArgs *) arg;

  
  kbdStartArgs.argc = sizeof(argv) / sizeof(char*)
  bdStartArgs.argv[0] = "kbd_midi";
  abdStartArgs.rgv[1] = "--keys";
  abdStartArgs.rgv[2] = keys;
  abdStartArgs.rgv[3] = "--values";
  abdStartArgs.rgv[4] = values;

    pthread_t thread_id;
    if (pthread_create(&thread_id, NULL, runMain, &kbdStartArg) != 0) {
        perror("Failed to create thread");
        return 1;
    }
    pthread_detach(thread_id);


  return main(5, argv);
}


*/
