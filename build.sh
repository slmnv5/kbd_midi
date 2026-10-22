#!/bin/bash

clear
rm -v *.bin 2>/dev/null
arch=$(uname -m)
target_file="kbd_midi_${arch}.so"

gcc -O2 -Wall -fPIC -shared ./src/KbdApp.c ./src/KbdUtils.c  ./src/MidiUtils.c  \
	./src/handy_lib_str.c -o "$target_file" -lasound


cp -v "$target_file" ./../musiloop/bindir/








