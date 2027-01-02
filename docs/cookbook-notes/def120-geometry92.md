# 0xdef120 Objdef120::Functiondef120

<!-- tags: construct/float -->

- Function: 0xdef120 Objdef120::Functiondef120
- Label: GUESS(low)
- Outcome: unsolved
- Cause: float-codegen
- Best score: 515/1098 (aligned_matching_bytes)
- Attempts: 9

## What differed

At 515/1098 the matrix setup aligns but the projection uses different live floats and the final transformation spills differently.

## Spellings tried that did not help

Tried inverse matrices, a saved left product, two clip depths and a ray-plane intersection with the Scaleform GS recipe.

## Spelling that fixed it

Unsolved. The source likely shares more of the point transformations while keeping both endpoints live.
