# 0x54d7a0 Obj54d7a0::Function54d7a0

<!-- tags: wall/register-schedule -->

- Function: 0x54d7a0 Obj54d7a0::Function54d7a0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 554/956 (aligned_matching_bytes)
- Attempts: 3

## What differed

The frame saves differ and the header handles a missing group safely where the original assumes valid metadata.

## Spellings tried that did not help

Printed group details and relative transforms using a shared small array and a handle lookup with a local raw pointer.

## Spelling that fixed it

Unsolved. The header fallback and reference lifetime may change which registers stay live across formatting calls.
