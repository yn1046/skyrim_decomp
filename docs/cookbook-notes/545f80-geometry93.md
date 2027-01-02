# 0x545f80 Obj545f80::Function545f80

<!-- tags: wall/register-schedule -->

- Function: 0x545f80 Obj545f80::Function545f80
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 440/1056 (aligned_matching_bytes)
- Attempts: 4

## What differed

The element cleanup call and stack layout differ. The target range also exceeds the reported function size by one byte.

## Spellings tried that did not help

Counted keys with a scratch array, resized small arrays and reserved the value lists before inserting records.

## Spelling that fixed it

Unsolved. Inlining the array destruction helpers may have changed both the frame size and the cleanup sequence.
