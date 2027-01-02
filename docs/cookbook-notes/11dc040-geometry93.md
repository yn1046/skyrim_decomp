# 0x11dc040 Obj11dc040::Function11dc040

<!-- tags: construct/float -->

- Function: 0x11dc040 Obj11dc040::Function11dc040
- Label: GUESS(low)
- Outcome: unsolved
- Cause: float-codegen
- Best score: 593/1067 (aligned_matching_bytes)
- Attempts: 10

## What differed

At 593/1067 the clamp uses fewer branches and the parameter and step trade registers. The horizontal radius also uses different temporary floats.

## Spellings tried that did not help

Adapted the sibling turn-radius visitor to scalar points, scoped output arguments, fast math and a bounded estimate for the sampling step.

## Spelling that fixed it

Unsolved. The estimate may be clamped within a separate path query. The shared point constructor and copy semantics affect which components stay live.
