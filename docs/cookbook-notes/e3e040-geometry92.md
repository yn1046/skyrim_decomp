# 0xe3e040 Obje3e040::Functione3e040

<!-- tags: construct/loop -->

- Function: 0xe3e040 Obje3e040::Functione3e040
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 434/1110 (aligned_matching_bytes)
- Attempts: 5

## What differed

At 434/1110 the scanner inlines all six loops but lacks extra equal-character exit branches and uses a smaller frame.

## Spellings tried that did not help

Tried a bounded wide vs narrow comparison, grouped named references, and a shared restore path for malformed numeric references.

## Spelling that fixed it

Unsolved. A common comparator probably handles other end conditions. Duplicating the equal result without a real reason was avoided.
