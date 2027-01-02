# 0x10c5620 Obj10c5620::Function10c5620

<!-- tags: wall/register-schedule -->

- Function: 0x10c5620 Obj10c5620::Function10c5620
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 689/960 (aligned_matching_bytes)
- Attempts: 8

## What differed

The bounds share storage with a different temporary. The contact point and normal are copied into the temporary before growing the array.

## Spellings tried that did not help

Used two loops over model space transforms, scoped bounds, a named cast result, a contact array and a temporary list of child bones.

## Spelling that fixed it

Unsolved. The contact copy may use a specialized array operation that keeps the two vectors live through growth.
