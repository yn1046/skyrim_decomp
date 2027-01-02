# 0x6d25c0 Obj6d25c0::Function6d25c0

<!-- tags: wall/register-schedule -->

- Function: 0x6d25c0 Obj6d25c0::Function6d25c0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 407/1138 (aligned_matching_bytes)
- Attempts: 5

## What differed

The compiler uses a smaller frame, saves fewer vector registers and omits the unused hit coordinate copies.

## Spellings tried that did not help

Reconstructed the typed ray query, interpolated the hit, and laid out the controller vector by component.

## Spelling that fixed it

Unsolved. The original vector conversion and line segment helpers likely create additional temporaries.
