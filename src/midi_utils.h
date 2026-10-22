#ifndef MIDIUTILS_H
#define MIDIUTILS_H

#include "KbdUtils.h"
#include "pch.h"

void sendMidiEvent(MidiOutClient moc, char byte1, char byte2);
int openMidiOutPort(snd_seq_t **seq, int *portId, const char *name);
int checkInputClientExists(const char *partOfName);
#endif
