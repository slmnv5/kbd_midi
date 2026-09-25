#!/bin/bash

clear
rm -v *.bin 2>/dev/null
arch=$(uname -m)
trgt="kbd_midi_${arch}.so"
gcc  -O2 -Wall -fPIC -shared ./src/KbdApp.c ./src/KbdUtils.c  ./src/MidiUtils.c  -o "$trgt" -lasound -lpthread
echo "built $trgt"
cp -v "$trgt" ./../musiloop/mylib/

