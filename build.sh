#!/bin/bash

clear

cp -v ./../handy_string/handy_string.* ./src/
cp -v ./../handy_list/handy_list.* ./src/

rm -v *.bin 2>/dev/null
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


cp -v "$target_file" ./../musiloop/bindir/ || exit 1







