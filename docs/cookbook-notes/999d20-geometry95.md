# 0x999d20 Obj999d20::Function999d20

<!-- tags: construct/loop -->

- Function: 0x999d20 Obj999d20::Function999d20
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 685/1146 (aligned_matching_bytes)
- Attempts: 2

## What differed

The frame stores the receiver and handle in different places and the linked loop uses a different exit.

## Spellings tried that did not help

Used shared movie values and a handle lookup, cached the resolved reference and bounded the linked-entry traversal.

## Spelling that fixed it

Unsolved. The loop follows a trusted next index in the target while the draft stops safely at an invalid one.
