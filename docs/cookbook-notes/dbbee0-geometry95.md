# 0xdbbee0 Objdbbee0::Functiondbbee0

<!-- tags: abi/exception -->

- Function: 0xdbbee0 Objdbbee0::Functiondbbee0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 1130/1175 (aligned_matching_bytes)
- Attempts: 7

## What differed

At 1130/1175 the initialization of the day and one nonvolatile save change order. The size matches but the unwind record starts the save later.

## Spellings tried that did not help

Used the shared date and formatter, an absolute negative timestamp, reference arguments, and an inline month and day helper.

## Spelling that fixed it

Unsolved. The local day escapes as a format argument. Reordering it around the receiver cast or returning both calendar fields by reference kept the same schedule.
