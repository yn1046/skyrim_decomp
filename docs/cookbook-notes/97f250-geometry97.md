# 0x97f250 Obj97f250::Function97f250

<!-- tags: wall/register-schedule -->

- Function: 0x97f250 Obj97f250::Function97f250
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 1030/1180 (aligned_matching_bytes)
- Attempts: 6

## What differed

Both queries still pass coordinates in different registers and target deletion includes extra null tests.

## Spellings tried that did not help

Tested a pointer result, packed input constructor, explicit coordinate copy and release through the holding object.

## Spelling that fixed it

Unsolved. Different selection ownership and point copy conventions likely affect temporary lifetimes.
