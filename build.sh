#!/bin/bash

clear

cp -v ./../handy_string/handy_string.* ./src/
cp -v ./../handy_list/handy_list.* ./src/

rm -v *.bin 2>/dev/null
arch=$(uname -m)
target_file="kbd_midi_${arch}.so"

gcc -O2 -Wall -fPIC -shared -fvisibility=hidden ./src/kbd_app.c \
  ./src/kbd_utils.c  ./src/midi_utils.c  \
  ./src/handy_string.c -o "$target_file" -lasound


cp -v "$target_file" ./../musiloop/bindir/








