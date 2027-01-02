# 0x6465c0 Obj6465c0::Function6465c0

<!-- tags: wall/register-schedule -->

- Function: 0x6465c0 Obj6465c0::Function6465c0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 957/1138 (aligned_matching_bytes)
- Attempts: 4

## What differed

The three indexed tables use different base registers and the period lookup omits an extra range check.

## Spellings tried that did not help

Scoped each date object to its token and tested equivalent period and duration branches.

## Spelling that fixed it

Unsolved. The period helper likely accepts an arbitrary index and checks its range separately from the outer loop.
