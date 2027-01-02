# 0x47fb20 Obj47fb20::Function47fb20

<!-- tags: wall/inlining -->

- Function: 0x47fb20 Obj47fb20::Function47fb20
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 246/988 (aligned_matching_bytes)
- Attempts: 2

## What differed

The generated function is longer and retains additional branches through the companion and reference checks.

## Spellings tried that did not help

Modeled companion lookup with an output handle and checked the world, cell, radius, timing and height conditions.

## Spelling that fixed it

Unsolved. Early returns change the shared cleanup paths and the compiler may keep the two smart pointers live in different registers.
