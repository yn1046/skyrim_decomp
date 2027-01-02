# 0xb5ac50 Objb5ac50::Functionb5ac50

<!-- tags: construct/loop -->

- Function: 0xb5ac50 Objb5ac50::Functionb5ac50
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 453/1111 (aligned_matching_bytes)
- Attempts: 10

## What differed

453/1111 aligned. Island allocation, the first range copy and the nested entity collection keep the zero and loop bounds in different registers.

## Spellings tried that did not help

Used shared timing and array helpers, checked the six borders and combined fixed, active and inactive island ranges before collision.

## Spelling that fixed it

Unsolved. The total assumes a fixed island, even though its copy is conditional. Factoring out the range join changed inlining and several register lifetimes.
