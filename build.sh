#!/bin/bash

clear
rm -v *.bin
arch=$(uname -m)
trgt_bin="kbd_midi_${arch}.bin"
gcc  -O2 -Wall -fPIC ./src/main.c ./src/KbdUtils.c  ./src/MidiUtils.c  -o "$trgt_bin" -lasound
echo "built $trgt_bin"
cp -v "$trgt_bin" ./../musiloop/mylib/

