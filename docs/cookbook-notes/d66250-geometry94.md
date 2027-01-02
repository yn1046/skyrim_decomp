# 0xd66250 Objd66250::Functiond66250

<!-- tags: abi/exception -->

- Function: 0xd66250 Objd66250::Functiond66250
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 929/1109 (aligned_matching_bytes)
- Attempts: 9

## What differed

929/1109 aligned. The proxy lookup branches differently. Even with equal length the verifier reports missing unwind coverage.

## Spellings tried that did not help

Used a weak sprite lookup, signed array subscripts, an inline built-in flag test and shared lazy initialization for three clip setters.

## Spelling that fixed it

Unsolved. Conditional sharing in the proxy lookup shifts the save ranges. Enabling C++ EH added a frame slot absent from the target.
