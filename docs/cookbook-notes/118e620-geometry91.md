# 0x118e620 Obj118e620::Function118e620

<!-- tags: wall/register-schedule -->

- Function: 0x118e620 Obj118e620::Function118e620
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 305/1118 (aligned_matching_bytes)
- Attempts: 6

## What differed

The width stays live through the search and both pool lookups retain different entries. The creation path initializes fields in a different order.

## Spellings tried that did not help

Tried separate color and depth pools, two passes to find reusable targets, and a scoped lock around texture construction.

## Spelling that fixed it

Unsolved. The lookup may be an inline pool method with separate size and reference checks and a reference wrapper for the new texture.
