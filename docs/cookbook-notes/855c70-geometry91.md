# 0x855c70 Obj855c70::Function855c70

<!-- tags: wall/register-schedule -->

- Function: 0x855c70 Obj855c70::Function855c70
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 395/1003 (aligned_matching_bytes)
- Attempts: 5

## What differed

The compiler saves fewer registers while resolving the actor and comparing new threats to retained entries.

## Spellings tried that did not help

Used timed updates, scoped actor handle resolution, a scratch list of retained threats and a membership scan.

## Spelling that fixed it

Unsolved. The lifetime of the retained actor and list count may differ across the two nested scans.
