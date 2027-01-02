# 0xd56450 Objd56450::Functiond56450

<!-- tags: wall/register-schedule -->

- Function: 0xd56450 Objd56450::Functiond56450
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 570/1065 (aligned_matching_bytes)
- Attempts: 10

## What differed

At 570/1065 the guards agree. The inner matrix lives near the stack cookie and the outer position begins 16 bytes earlier.

## Spellings tried that did not help

Combined the shared script call and character placement types with a typed bitmap owner and scoped child placement.

## Spelling that fixed it

Unsolved. The default matrix is probably constructed directly in a shorter lived slot, leaving more registers free across child creation.
