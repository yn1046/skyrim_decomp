# 0x9ae1c0 Obj9ae1c0::Function9ae1c0

<!-- tags: wall/register-schedule -->

- Function: 0x9ae1c0 Obj9ae1c0::Function9ae1c0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 579/1048 (aligned_matching_bytes)
- Attempts: 4

## What differed

The count stays in a register and the retained entry cleanup uses different stack temporaries.

## Spellings tried that did not help

Read endian-aware words, retained pairs in the engine array and loaded named bindings with intrusive pointers.

## Spelling that fixed it

Unsolved. The reference assignment and stream helper boundaries likely change which values can escape to the caller.
