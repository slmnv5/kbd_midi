#!/bin/bash

clear
rm -v *.bin
arch=$(uname -m)
trgt="kbd_midi_${arch}.so"
gcc  -O2 -Wall -fPIC ./src/KbdApp.c ./src/KbdUtils.c  ./src/MidiUtils.c  -o "$trgt" -lasound
echo "built $trgt"
cp -v "$trgt" ./../musiloop/mylib/

./"$trgt"

