# 0x4be350 Obj4be350::Function4be350

<!-- tags: wall/register-schedule -->

- Function: 0x4be350 Obj4be350::Function4be350
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 399/1168 (aligned_matching_bytes)
- Attempts: 4

## What differed

The frame is smaller and corner indices are saved differently around the two vertex tests.

## Spellings tried that did not help

Tried edge masks, unsigned corner offsets and a vertex accessor while keeping triangle links and door updates explicit.

## Spelling that fixed it

Unsolved. Different edge accessors or corner index widths may affect both sign extension and register pressure.
