# 0x214f40 Obj214f40::Function214f40

<!-- tags: construct/loop -->

- Function: 0x214f40 Obj214f40::Function214f40
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 719/1026 (aligned_matching_bytes)
- Attempts: 6

## What differed

The category loop and the register allocation for the visitor still differ.

## Spellings tried that did not help

Built a typed visitor with a map workspace, signed category loop and separate root selection helper.

## Spelling that fixed it

Unsolved. The inlined weight lookup and root ancestry test likely alter how the compiler unrolls the loop.
