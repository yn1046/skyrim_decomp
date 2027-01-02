# 0x1bec90 Obj1bec90::Function1bec90

<!-- tags: construct/loop -->

- Function: 0x1bec90 Obj1bec90::Function1bec90
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 801/960 (aligned_matching_bytes)
- Attempts: 9

## What differed

The second list advances through a different temporary and both array loops advance their cursor earlier.

## Spellings tried that did not help

Expanded both file selection loops, clamped the shared depth after each atomic update and used postincrement in the array walks.

## Spelling that fixed it

Unsolved. The iterator update may need a distinct expression from a simple pointer increment to preserve the loop ordering.
