# 0x471dd0 Obj471dd0::Function471dd0

<!-- tags: wall/register-schedule -->

- Function: 0x471dd0 Obj471dd0::Function471dd0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 589/1096 (aligned_matching_bytes)
- Attempts: 3

## What differed

The compiler keeps the force flag in a saved register and uses a smaller frame for the temporary path requests.

## Spellings tried that did not help

Validated the target through a held reference, retained request copies around both calls and tested both floating point recipes.

## Spelling that fixed it

Unsolved. The request copy lifetimes and target pointer reloads may alter register pressure across the allocation and cleanup.
