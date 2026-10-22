#!/bin/bash

clear
rm -v *.bin *.so
arch=$(uname -m)
target_file="kbd_midi_${arch}.bin"

gcc  -O2 -Wall ./src/kbd_app.c ./src/kbd_utils.c  \
  ./src/midi_utils.c ./src/handy_lib_str.c -o "$target_file" -lasound

./"$target_file" --keys 1,2,3 --values 10,20,30 --test

