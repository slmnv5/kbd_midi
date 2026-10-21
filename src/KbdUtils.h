
#ifndef BIGUTILS_H
#define BIGUTILS_H

#include "pch.h"
#include "str_utils.h"

#define MAX_TOKEN_COUNT 100
#define MAX_TOKEN_LEN 64


typedef struct {
  list_sview_t  keys;
  list_sview_t  values;
 
  char showKeyPressed; // used in test mode
  char sendCc;
  char channel; // MIDI channel to create
  char velocity;

  char *clientName; // MIDI client to create

  snd_seq_t *seqHandle;
  int portId;

} MidiOutClient;

int parseKbdMaping(MidiOutClient *moc, const char *noteKeys, const char *notes);
int readKbd(MidiOutClient *moc, char *byte1, char *byte2, int fd);

const char *findKeyboardDevice();

#endif
