# 0x7042a0 Obj7042a0::Function7042a0

<!-- tags: wall/inlining -->

- Function: 0x7042a0 Obj7042a0::Function7042a0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 654/1184 (aligned_matching_bytes)
- Attempts: 5

## What differed

The actor state tests use different registers. The interruption branch lacks the repeated resource state check.

## Spellings tried that did not help

Compared early return and nested paths, a separate distance flag and cached handle access.

## Spelling that fixed it

Unsolved. The shared original activity helpers may repeat checks that are redundant when written directly.
