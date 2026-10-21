
#ifndef BIGUTILS_H
#define BIGUTILS_H

#include "generic_list.h"
#include "pch.h"
#include "str_utils.h"

#define MAX_TOKEN_COUNT 100
#define MAX_TOKEN_LEN 64

typedef struct {
  str_view_t key;
  int value;
} kv;

DEFINE_LIST(kv, kv, sview_compare(a.key, b.key));

typedef struct {
  list_sview_t keys;
  list_sview_t values;
  list_kv_t kv_map;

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
