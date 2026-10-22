#ifndef MIDIUTILS_H
#define MIDIUTILS_H

#include "kbd_utils.h"
#include "pch.h"

void sendMidiEvent(client_info_t moc, char byte1, char byte2);
int openMidiOutPort(snd_seq_t **seq, int *portId, const char *name);
int checkInputClientExists(const char *partOfName);
#endif
