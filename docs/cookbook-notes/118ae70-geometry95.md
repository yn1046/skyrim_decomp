# 0x118ae70 Obj118ae70::Function118ae70

<!-- tags: wall/register-schedule -->

- Function: 0x118ae70 Obj118ae70::Function118ae70
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 534/1190 (aligned_matching_bytes)
- Attempts: 10

## What differed

534/1190 aligned. Both blend changes expand but the temporary set spans fewer saved registers and the map parameters are scheduled differently.

## Spellings tried that did not help

Used the shared dynamic vertex buffer layout, a template for two blend tables, explicit vertex fields and discard or append mapping.

## Spelling that fixed it

Unsolved. The map offset lifetime affects register reuse across the strip upload. Explicit fields avoided extra shuffles from assigning a whole vertex.
