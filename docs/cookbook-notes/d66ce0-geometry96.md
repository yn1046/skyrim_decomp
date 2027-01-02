# 0xd66ce0 Objd66ce0::Functiond66ce0

<!-- tags: wall/inlining -->

- Function: 0xd66ce0 Objd66ce0::Functiond66ce0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 278/1182 (aligned_matching_bytes)
- Attempts: 6

## What differed

278/1182 aligned at best. The context load precedes the property index calculation and the last rectangle update branches differently.

## Spellings tried that did not help

Used the shared property table and heap, an interned key, two tri-state options and a rectangle initialized to four zero coordinates.

## Spelling that fixed it

Unsolved. The string factory inlines before the length scan. The shared success exit and common region invalidation also depend on case ordering.
