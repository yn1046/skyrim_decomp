# 0x3f7f80 Obj3f7f80::Function3f7f80

<!-- tags: wall/register-schedule -->

- Function: 0x3f7f80 Obj3f7f80::Function3f7f80
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 304/1070 (aligned_matching_bytes)
- Attempts: 6

## What differed

Frame size and scheduling differ when building the inverse matrix and normalizing the target direction.

## Spellings tried that did not help

Combined a transposed inverse transform, vector returns, scalar quaternion conversion and refined reciprocal length.

## Spelling that fixed it

Unsolved. The lifetimes of the two transform buffers and the vector results probably overlap differently.
