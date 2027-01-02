# 0x820ab0 Obj820ab0::Function820ab0

<!-- tags: construct/loop -->

- Function: 0x820ab0 Obj820ab0::Function820ab0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 397/1168 (aligned_matching_bytes)
- Attempts: 5

## What differed

The loops hold different registers, with fewer saves in the prologue and extra loads when dispatching node calls.

## Spellings tried that did not help

Separated target removal, tested a handle member and value resolver, and split the player exit from the group check.

## Spelling that fixed it

Unsolved. The lifetime of each resolved handle may affect local allocation across all four loops.
