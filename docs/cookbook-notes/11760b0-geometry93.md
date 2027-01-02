# 0x11760b0 Obj11760b0::Function11760b0

<!-- tags: construct/loop -->

- Function: 0x11760b0 Obj11760b0::Function11760b0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 480/1062 (aligned_matching_bytes)
- Attempts: 2

## What differed

At 480/1062 the stack frame omits its base pointer. The path survives in a saved register across the retry loop. Timing ran out after the second score.

## Spellings tried that did not help

Used the shared stream, pooled load arguments, a state loop with a completion flag and an inline read into the named record.

## Spelling that fixed it

Unsolved. The path may be a mutable local updated from the stream on a successful exchange. This would change its lifetime across resource creation.
