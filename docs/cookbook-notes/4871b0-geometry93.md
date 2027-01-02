# 0x4871b0 Obj4871b0::Function4871b0

<!-- tags: wall/register-schedule -->

- Function: 0x4871b0 Obj4871b0::Function4871b0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 525/1086 (aligned_matching_bytes)
- Attempts: 4

## What differed

Several saved registers differ across the initial resolution and path update, with different cleanup call boundaries.

## Spellings tried that did not help

Modeled the path request with two handle resolutions, a scoped allocation context and separate direct and special paths.

## Spelling that fixed it

Unsolved. The pointer assignment and temporary path lifetimes likely affect the compiler inlining budget.
