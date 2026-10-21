#!/bin/bash

clear
rm -v *.bin *.so
arch=$(uname -m)
target_file="kbd_midi_${arch}.bin"

gcc  -O2 -Wall ./src/KbdApp.c ./src/KbdUtils.c  \
  ./src/MidiUtils.c ./src/handy_lib_str.c -o "$target_file" -lasound

./"$target_file" --keys 1,2,3 --values 10,20,30 --test

