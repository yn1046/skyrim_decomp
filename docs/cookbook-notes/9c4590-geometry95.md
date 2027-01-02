# 0x9c4590 Obj9c4590::Function9c4590

<!-- tags: wall/register-schedule -->

- Function: 0x9c4590 Obj9c4590::Function9c4590
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 582/1113 (aligned_matching_bytes)
- Attempts: 4

## What differed

The temporary values use fewer initialization stores and the compiler keeps the original context in a different register.

## Spellings tried that did not help

Used the shared hash maps, a retained runtime object and one scratch message. Bound the reference cleanup from the unwind states.

## Spelling that fixed it

Unsolved. The generic value and smart pointer probably have different construction boundaries.
