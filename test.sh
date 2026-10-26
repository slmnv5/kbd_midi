#!/bin/bash

clear

rm -v *.bin *.so
arch=$(uname -m)
target_file="kbd_midi_${arch}.bin"

gcc  -O2 -Wall -fvisibility=hidden \
  ./src/main.c ./src/kbd_utils.c ./src/midi_utils.c ./src/handy_string.c \
  -o "$target_file" -lasound

./"$target_file" --keys 1,2,3 --values 10,20,30 --test

