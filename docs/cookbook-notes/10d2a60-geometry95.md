# 0x10d2a60 Obj10d2a60::Function10d2a60

<!-- tags: construct/loop -->

- Function: 0x10d2a60 Obj10d2a60::Function10d2a60
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 693/1162 (aligned_matching_bytes)
- Attempts: 10

## What differed

693/1162 aligned. The transform loop uses the opposite pointer as its base and the input and second body use different saved registers.

## Spellings tried that did not help

Used the shared collision and timer helpers, a snapshot of the relative transform and scoped slab buffers with a reverse sphere loop.

## Spelling that fixed it

Unsolved. Taking a transform snapshot restored vector loads ahead of the loop. The index and two buffer lifetimes still alter allocation across the field query.
