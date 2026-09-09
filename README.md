# midi_kbd - MIDI controller out of computer keyboard.


converting old project form c++ to c
....





This Linux application uses typing keyboard to generate MIDI notes. Notes assigned to keys in config file: [kbdmap.txt](kbdmap.txt). Key press and release events generate separate note ON and note OFF messages. Notes velocity is fixed.
It creates MIDI OUT port. In Linux reading keyboard events requires root access so this should be run using sudo:

sudo midi_kbd -k kbdmap.txt





 