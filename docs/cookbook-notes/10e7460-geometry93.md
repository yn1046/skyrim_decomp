# 0x10e7460 Obj10e7460::Function10e7460

<!-- tags: wall/register-schedule -->

- Function: 0x10e7460 Obj10e7460::Function10e7460
- Label: GUESS(low)
- Outcome: unsolved
- Cause: operand-order
- Best score: 1128/1134 (aligned_matching_bytes)
- Attempts: 9

## What differed

At 1128/1134 the only difference is the base and index order in the accumulation of a face vertex count into the running offset.

## Spellings tried that did not help

Scoped the hull input as a temporary, used the shared heap arrays and compared direct subscripts, a typed accessor and an indexed owner.

## Spelling that fixed it

Unsolved. Both operands have equal scale. A typed element accessor fixed the offset store but did not change the order for the following addition.
