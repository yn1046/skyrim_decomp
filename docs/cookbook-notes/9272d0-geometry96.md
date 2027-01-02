# 0x9272d0 Obj9272d0::Function9272d0

<!-- tags: wall/inlining -->

- Function: 0x9272d0 Obj9272d0::Function9272d0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 1129/1151 (aligned_matching_bytes)
- Attempts: 7

## What differed

The base lookup branches differ, as do the spell argument register and a null entry jump. Cleanup has an unbound delete.

## Spellings tried that did not help

Cached the integer cost and selected gem, narrowed charge to an unsigned short and varied the base lookup.

## Spelling that fixed it

Unsolved. The compiler likely optimized an inline entry accessor or a different selection wrapper.
