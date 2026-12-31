#!/bin/bash

clear

rm -v *.so *.bin 2>/dev/null
os=$(uname -s)

if [[ "$os" != *Linux* ]]; then
    echo "Unsupported OS: $os"
    exit 1
fi

arch=$(uname -m)
target_file="kbd_midi_${arch}.bin"

gcc -O2 -Wall -fPIC -fvisibility=hidden \
  ./src/main.c ./src/kbd_utils.c  ./src/midi_utils.c ./src/handy_string.c \
  -o "$target_file" -lasound

if [ ! -f "$target_file" ]; then exit 1; fi

# optional update
cp -v "$target_file" ./../musiloop/bindir/ 2>/dev/null







