#!/bin/bash

clear
rm -v *.bin 2>/dev/null
arch=$(uname -m)
target_file="kbd_midi_${arch}.so"
lib_file="handy_lib_${arch}.a"

gcc  -O2 -Wall -fPIC -shared ./src/KbdApp.c ./src/KbdUtils.c  ./src/MidiUtils.c  "$lib_file" -o "$target_file" -lasound


cp -v "$target_file" ./../musiloop/mylib/








