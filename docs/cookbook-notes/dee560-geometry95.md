# 0xdee560 Objdee560::Functiondee560

<!-- tags: construct/loop -->

- Function: 0xdee560 Objdee560::Functiondee560
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 313/1178 (aligned_matching_bytes)
- Attempts: 6

## What differed

313/1178 aligned. The two clip reciprocals stay in registers, the matrix has different stack offsets and the vector saves move into the loop.

## Spellings tried that did not help

Built nine cells from two rectangles, transformed each diagonal and clipped it before emitting scaled geometry and normalized texture coordinates.

## Spelling that fixed it

Unsolved. An indexed loop got the right size but still retained both reciprocals and reused a different corner for the iteration pointer.
