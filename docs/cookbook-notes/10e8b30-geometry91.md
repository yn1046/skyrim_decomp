# 0x10e8b30 Obj10e8b30::Function10e8b30

<!-- tags: wall/register-schedule -->

- Function: 0x10e8b30 Obj10e8b30::Function10e8b30
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 920/1048 (aligned_matching_bytes)
- Attempts: 6

## What differed

A local position gives the correct size. A face index lookup uses a different address calculation and the plane normal lives in a different temporary.

## Spellings tried that did not help

Tried a shared temporary array for retained entries, face projection with a normalized cross product and a local copy of the input point.

## Spelling that fixed it

Unsolved. The position and projection helper may use a vector reference or a copy taken at a different stage in the face computation.
