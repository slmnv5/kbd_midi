#!/bin/bash

clear
rm -v *.bin *.so
arch=$(uname -m)
trgt="kbd_midi_${arch}.bin"
gcc  -O2 -Wall -fPIC ./src/KbdApp.c ./src/KbdUtils.c  ./src/MidiUtils.c  -o "$trgt" -lasound
echo "built $trgt"
cp -v "$trgt" ./../musiloop/mylib/

./"$trgt" --keys 1,2,3 --values 10,20,30 --test

