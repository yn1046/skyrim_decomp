# 0xb1ecb0 Objb1ecb0::Functionb1ecb0

<!-- tags: wall/register-schedule -->

- Function: 0xb1ecb0 Objb1ecb0::Functionb1ecb0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 258/1116 (aligned_matching_bytes)
- Attempts: 10

## What differed

258/1116 aligned. Even at equal size the owner and mapped index trade registers and the type load uses an extra address calculation.

## Spellings tried that did not help

Remapped variable and property indices separately, used hkBool for the mode, saved the registries and shared the final signed type load.

## Spelling that fixed it

Unsolved. The two maps and lifetime of the selected type entry affect how MSVC shares the dispatch code and spills the flags.
