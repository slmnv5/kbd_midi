# kbd_midi - MIDI controller out of computer keyboard.

This Linux only application creates MIDI OUT port and uses typing keyboard to generate MIDI messages. 
Key press and release events generate separate note ON/OFF or CC messages. 
Keys, assigned notes, note/CC velocity, channel, ... are passed as input parameters. 
 
In Linux reading keyboard events requires root access or user membership in a group "Input".


;keyboard_keys  -- keys on computer keyboard if using keyboard as MIDI IN
keyboard_keys : 1, 2, 3, 4, q, w
;keyboard_keys : `, 4, 8, =, pgup, kp-

