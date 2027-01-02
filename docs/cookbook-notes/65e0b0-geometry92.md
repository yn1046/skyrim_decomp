# 0x65e0b0 Obj65e0b0::Function65e0b0

<!-- tags: construct/loop -->

- Function: 0x65e0b0 Obj65e0b0::Function65e0b0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 779/891 (aligned_matching_bytes)
- Attempts: 8

## What differed

The world scan loads its count before the identifier branch and emits a shorter loop.

## Spellings tried that did not help

Used scalar point construction, distinct half-cell constants, guarded scene setup and empty-world checks.

## Spelling that fixed it

Unsolved. Common subexpression elimination likely merged size reads on the successful and advancing paths.
