# 0x44b5a0 Obj44b5a0::Function44b5a0

<!-- tags: wall/register-schedule -->

- Function: 0x44b5a0 Obj44b5a0::Function44b5a0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 1034/1075 (aligned_matching_bytes)
- Attempts: 6

## What differed

Registry initialization and address selection in the entry copy differ. The published range is one byte longer than the symbol size.

## Spellings tried that did not help

Used the scratch array header, value-initialized a static registry and allocated both final arrays through the engine heap.

## Spelling that fixed it

Unsolved. The compiler may be splitting the registry zero-fill around default initialization of its metadata.
