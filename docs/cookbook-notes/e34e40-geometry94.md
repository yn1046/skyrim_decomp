# 0xe34e40 Obje34e40::Functione34e40

<!-- tags: construct/loop -->

- Function: 0xe34e40 Obje34e40::Functione34e40
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 709/1115 (aligned_matching_bytes)
- Attempts: 8

## What differed

At 709/1115 each classifier gets a separate table base. The column delta stays in a register longer, and the quoted loop reloads the limit less often.

## Spellings tried that did not help

Used shared character classifiers in a wide style tokenizer. Tested an advance helper, captured characters and a constant end pointer.

## Spelling that fixed it

Unsolved. The original table storage may be visible within one translation unit. The number loop already consumes dots before testing for another decimal point.
