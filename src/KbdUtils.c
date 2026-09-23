#include "KbdUtils.h"
#include "KbdCodes.h"

void toUpperCase(char *str) {
  while (*str) {
    *str = toupper((unsigned char)*str);
    str++;
  }
}

void strip(char *str) {
  if (!str)
    return;

  char *start = str;
  while (isspace((unsigned char)*start))
    start++;

  char *end = start + strlen(start);

  while (end > start && isspace((unsigned char)*(end - 1)))
    end--;

  *end = '\0';

  if (start != str)
    memmove(str, start, end - start + 1);
}

#define BITS_PER_LONG (8 * sizeof(long))
#define NBITS(x) ((((x)-1) / BITS_PER_LONG) + 1)
#define OFF(x) ((x) % BITS_PER_LONG)
#define BIT(x) (1UL << OFF(x))
#define LONG(x) ((x) / BITS_PER_LONG)
#define IS_SET(bit, array) ((array[LONG(bit)] >> OFF(bit)) & 1)
#define BUFF_SIZE 256

const char *findKeyboardDevice() {
  char *path = malloc(BUFF_SIZE);
  char name[BUFF_SIZE] = "Unknown";
  unsigned long bitmask[NBITS(KEY_MAX)];

  for (int i = 0; i < 32; i++) {
    snprintf(path, BUFF_SIZE, "/dev/input/event%d", i);

    int fd = open(path, O_RDONLY | O_NONBLOCK);
    if (fd < 0) {
      continue;
    }

    memset(bitmask, 0, sizeof(bitmask));
    if (ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(bitmask)), bitmask) >= 0) {
      if (IS_SET(KEY_A, bitmask)) {
        ioctl(fd, EVIOCGNAME(sizeof(name)), name);
        fprintf(stderr, "Keyboard found: %s, name: %s\n", path, name);
        close(fd);
        return path;
      }
    }
    close(fd);
  }
  free(path);
  fprintf(stderr, "No keyboard found\n");
  return NULL;
}

const char *findKeyboardDevice2() {
  FILE *fp = fopen("/proc/bus/input/devices", "r");
  if (!fp) {
    perror("Error opening /proc/bus/input/devices");
    return NULL;
  }

  char line[1024];
  int isRealKeyboard = 0;
  int hasKeyboardName = 0;
  char eventNode[64] = {0};
  char *devicePath = NULL;

  while (fgets(line, sizeof(line), fp)) {
    // A blank line signifies the end of a single device section
    if (strcmp(line, "\n") == 0 || strcmp(line, "\r\n") == 0) {
      if (hasKeyboardName && isRealKeyboard && strlen(eventNode) > 0) {
        devicePath = malloc(128);
        if (devicePath) {
          snprintf(devicePath, 128, "/dev/input/event%s", eventNode);
        }
        break; // Alphanumeric keyboard located; kill the loop
      }
      isRealKeyboard = 0;
      hasKeyboardName = 0;
      eventNode[0] = '\0';
      continue;
    }

    if (strncmp(line, "B: EV=", 6) == 0) {
      if (strstr(line, "120013") != NULL || strstr(line, "12001f") != NULL) {
        isRealKeyboard = 1;
      }
    } else if (strncmp(line, "H: Handlers=", 12) == 0) {
      char *p = strstr(line, "event");
      if (!p)
        continue;

      int i = 0;
      p += 5;
      while (*p >= '0' && *p <= '9' && i < 63) {
        eventNode[i++] = *p++;
      }
      eventNode[i] = '\0';
    } else if (strncmp(line, "N: Name=", 8) == 0) {
      toUpperCase(line);

      // Must contain KEYBOARD, but filter out secondary virtual channels
      if (strstr(line, "KEYBOARD") && !strstr(line, "CONSUMER") && !strstr(line, "SYSTEM")) {
        hasKeyboardName = 1;
      }
    }
  }

  fclose(fp);
  return devicePath; // Caller must free() this allocation!
}

int splitByDelim(TokenArr *arr, int *count, const char *str, const char delim) {
  int i = 0;
  *count = 0;

  while (str[i]) {
    if (delim == str[i]) {
      i++;
      continue;
    }
    if (*count >= MAX_TOKEN_COUNT) {
      fprintf(stderr, "splitByDelim() too many tokens\n");
      return -1;
    }
    int j = 0;
    while (str[i] && delim != str[i]) {
      if (j >= MAX_TOKEN_LEN - 1) {
        fprintf(stderr, "splitByDelim() too many chars in token\n");
        return -1;
      }
      (*arr)[*count][j++] = str[i++]; // Safely copy and advance i
    }

    (*arr)[*count][j] = '\0';
    (*count)++;
  }
  // strip spaces from token
  for (int i = 0; i < *count; i++) {
    strip((*arr)[i]);
  }
  return 0;
}

int parseKbdMaping(MidiOutClient *moc, const char *keys, const char *values) {
  if (splitByDelim(&moc->keyArr, &moc->valCount, values, ',') < 0) {
    fprintf(stderr, "parseKbdMaping() fail to parse --values");
    return -1;
  }
  for (int i = 0; i < moc->valCount; i++) {
    moc->valArr[i] = atoi(moc->keyArr[i]);
    if (moc->valArr[i] < 0 || moc->valArr[i] > 127) {
      fprintf(stderr, "parseKbdMaping() value not in range [1..127]: %s\n", moc->keyArr[i]);
      return -1;
    }
  }

  if (splitByDelim(&moc->keyArr, &moc->keyCount, keys, ',') < 0) {
    fprintf(stderr, "parseKbdMaping() fail to parse --keys");
    return -1;
  }
  if (moc->keyCount != moc->valCount) {
    fprintf(stderr, "parseKbdMaping() count of --keys and --values: %d != %d\n", moc->keyCount, moc->valCount);
    return -1;
  }
  return 0;
}

int readKbd(MidiOutClient moc, char *byte1, char *byte2, int fd) {
  struct input_event ev;

  ssize_t bytesRead = read(fd, &ev, sizeof(ev));

  if (bytesRead < (ssize_t)sizeof(ev)) {
    if (bytesRead == 0)
      return 0; // EOF / Device disconnected
    if (errno == EINTR)
      return 0; // Interrupted by system signal, retry later
    perror("Error reading event");
    return -1;
  }

  if (!(ev.type == EV_KEY && (ev.value == 0 || ev.value == 1)))
    return 0;

  if (ev.code == 1) {
    printf("Esc pressed, stop monitoring keyboard\n");
    return -1;
  }

  const char *keyName = getKeyName(ev.code);
  for (int k = 0; k < moc.keyCount; k++) {
    if (strcmp(moc.keyArr[k], keyName) != 0)
      continue;

    *byte1 = moc.valArr[k];
    *byte2 = (ev.value == 1) ? moc.velocity : 0; // Press = velocity, Release = 0

    if (moc.showKeyPressed) {
      fprintf(stdout, "Pressed key: %s, value: %d\n", keyName, *byte1);
    }
    return 1; // Successfully populated MIDI
  }
  if (moc.showKeyPressed) {
    fprintf(stdout, "Pressed key: %s, value: None\n", keyName);
  }

  return 0; // no key mapping
}
