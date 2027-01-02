# 0x47eee0 Obj47eee0::Function47eee0

<!-- tags: wall/register-schedule -->

- Function: 0x47eee0 Obj47eee0::Function47eee0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 921/1153 (aligned_matching_bytes)
- Attempts: 4

## What differed

Two handle slots are transposed and the compiler emits extra pointer tests and reloads. The path delete remains unbound.

## Spellings tried that did not help

Loaded the minimum distance before calling the destination, varied the stage check and cached the resolved actor.

## Spelling that fixed it

Unsolved. Path ownership or a temporary in the actor lookup may explain the stack order and reloads.
