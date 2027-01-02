# 0xcc8ea0 Objcc8ea0::Functioncc8ea0

<!-- tags: wall/inlining -->

- Function: 0xcc8ea0 Objcc8ea0::Functioncc8ea0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 652/985 (aligned_matching_bytes)
- Attempts: 8

## What differed

652/985 aligned. The stack order of the four samples and the best pair differs, and the sign mask uses a separate register.

## Spellings tried that did not help

Used the shared vector helpers, measured both signs of each basis axis and normalized four tangent samples by one common length.

## Spelling that fixed it

Unsolved. Four named directions restored the stack order, but the normal then lived in another register and the loop constants were scheduled differently.
