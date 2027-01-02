# 0xdce5e0 Objdce5e0::Functiondce5e0

<!-- tags: wall/register-schedule -->

- Function: 0xdce5e0 Objdce5e0::Functiondce5e0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 83/1140 (aligned_matching_bytes)
- Attempts: 7

## What differed

At 83/1140 the size agrees but the saved visitor and reference decrement trade registers. The switch table prevents most automatic binding.

## Spellings tried that did not help

Reused the script visitor and number formatter. Tested named value strings, a typed hash lookup and separate formatting and initialization bases.

## Spelling that fixed it

Unsolved. The writer may consume strings directly in some cases. Named temporaries restore the frame size while direct construction changes save locations.
