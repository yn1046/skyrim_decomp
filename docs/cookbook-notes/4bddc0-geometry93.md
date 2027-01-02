# 0x4bddc0 Obj4bddc0::Function4bddc0

<!-- tags: wall/register-schedule -->

- Function: 0x4bddc0 Obj4bddc0::Function4bddc0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 977/1081 (aligned_matching_bytes)
- Attempts: 9

## What differed

The compiler swaps the saved cell and zero registers throughout the first three visits.

## Spellings tried that did not help

Visited four adjacent cells, narrowed coordinates for lookup and retained each mesh past the temporary reference.

## Spelling that fixed it

Unsolved. The lifetime of the retained mesh across temporary destruction may affect scheduling and register choice.
