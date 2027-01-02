# 0x5212f0 Obj5212f0::Function5212f0

<!-- tags: construct/loop -->

- Function: 0x5212f0 Obj5212f0::Function5212f0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 690/984 (aligned_matching_bytes)
- Attempts: 4

## What differed

The texture allocation uses an immediate zero argument, and the wait loop and final release have different instruction scheduling.

## Spellings tried that did not help

Built a typed tile upload queue with a shared scratch buffer and tried direct and conditional waits for a free slot.

## Spelling that fixed it

Unsolved. The compiler may give the wait counter and resource temporary different live ranges across the texture creation and queue calls.
