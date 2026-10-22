
#ifndef BIGUTILS_H
#define BIGUTILS_H

#include "pch.h"
#include "handy_lib_list.h"
#include "handy_lib_str.h"


#define MAX_TOKEN_COUNT 100
#define MAX_TOKEN_LEN 64

typedef struct {
  str_view_t key;
  int value;
} kv;

static inline int kv_compare(a, b) {
    if a.key.
}

DEFINE_LIST(kv, kv, compare_str_view(a.key, b.key));

// keep key names and MIDI values 
typedef struct {
  list_kv_t kv_list; //  generic list of key as str_view, value as int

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
