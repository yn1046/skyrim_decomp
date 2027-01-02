# 0xaab320 Objaab320::Functionaab320

<!-- tags: wall/register-schedule -->

- Function: 0xaab320 Objaab320::Functionaab320
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 748/995 (aligned_matching_bytes)
- Attempts: 5

## What differed

748/995 aligned. The norm calculation reorders columns and a single pair of pivot indices survives into the rotation updates.

## Spellings tried that did not help

Used shared vector lengths and Jacobi rotations with a scalar pivot search. Tried separate angle and pivot helpers and reversed column order.

## Spelling that fixed it

Unsolved. The way matrix indexing is inlined may let the compiler reuse widened indices and change vector scheduling.
