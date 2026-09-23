
#ifndef BIGUTILS_H
#define BIGUTILS_H
#include "pch.h"

#define MAX_TOKEN_COUNT 100
#define MAX_TOKEN_LEN 64

typedef char TokenArr[MAX_TOKEN_COUNT][MAX_TOKEN_LEN];
typedef int ValuesArr[MAX_TOKEN_COUNT];

typedef struct {
  TokenArr keyArr;
  ValuesArr valArr;
  int keyCount;
  int valCount;

  char showKeyPressed; // used in test mode
  char sendCc;
  char channel; // MIDI channel to create
  char velocity;

  char *clientName; // MIDI client to create

  snd_seq_t *seqHandle;
  int portId;

} MidiOutClient;

void toUpperCase(char *str);
void strip(char *str);
int splitByDelim(TokenArr *arr, int *count, const char *str, const char delim);
int parseKbdMaping(MidiOutClient *moc, const char *noteKeys, const char *notes);
int readKbd(MidiOutClient moc, char *byte1, char *byte2, int fd);

const char *findKeyboardDevice();
const char *findKeyboardDevice2();

#endif
