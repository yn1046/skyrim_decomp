# 0xafb6b0 Objafb6b0::Functionafb6b0

<!-- tags: wall/register-schedule -->

- Function: 0xafb6b0 Objafb6b0::Functionafb6b0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 414/999 (aligned_matching_bytes)
- Attempts: 8

## What differed

414/999 aligned. The interpolation weight stays in a vector register, changing the register set across the clamped angle calculation.

## Spellings tried that did not help

Used shared pose lookup and vector math, checked the extra argument at the caller and copied the rotation and target before correcting it.

## Spelling that fixed it

Unsolved. The lifetime of the two rotations across the angle and axis calls likely determines whether the weight spills.
