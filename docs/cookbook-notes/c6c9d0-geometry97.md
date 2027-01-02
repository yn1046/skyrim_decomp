# 0xc6c9d0 Objc6c9d0::Functionc6c9d0

<!-- tags: wall/register-schedule -->

- Function: 0xc6c9d0 Objc6c9d0::Functionc6c9d0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 901/978 (aligned_matching_bytes)
- Attempts: 10

## What differed

901/978 aligned. The pending handle copy uses a different vector register and the entry expansion join lacks seven bytes of alignment.

## Spellings tried that did not help

Used a temporary flag array, kept the source by reference and split the null and duplicate checks. Factored out appending packed flags.

## Spelling that fixed it

Unsolved. The source lifetime, separate early exits and inlined array expansion may change allocation and loop alignment.
