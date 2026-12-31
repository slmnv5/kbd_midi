#!/bin/bash

clear

arch=$(uname -m)
target_file="kbd_midi_${arch}.bin"

#./build.sh || exit 1

./"$target_file" --keys 1,2,3,4,q,w --values 60,62,64,65,12,13 --test



