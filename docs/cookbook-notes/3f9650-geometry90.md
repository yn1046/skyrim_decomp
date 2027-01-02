# 0x3f9650 Obj3f9650::Function3f9650

<!-- tags: wall/register-schedule -->

- Function: 0x3f9650 Obj3f9650::Function3f9650
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 331/983 (aligned_matching_bytes)
- Attempts: 3

## What differed

The frame saves fewer registers and the packed rotation intermediates occupy different stack slots.

## Spellings tried that did not help

Used packed quaternion rotation, two guarded limit setters and a scoped slider description with a counted joint constructor.

## Spelling that fixed it

Unsolved. The compiler may spill the two temporary axes differently across the rotation setup calls.
