# 0x3732a0 Obj3732a0::Function3732a0

<!-- tags: wall/register-schedule -->

- Function: 0x3732a0 Obj3732a0::Function3732a0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 154/995 (aligned_matching_bytes)
- Attempts: 4

## What differed

The separator extraction remains an external call and the stream cleanup uses a smaller frame.

## Spellings tried that did not help

Parsed pairs with formatted stream extraction, tried both stream status checks and factored the pair read into a helper.

## Spelling that fixed it

Unsolved. Different library inlining choices may explain the missing separator handling and associated stream cleanup.
