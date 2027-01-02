# 0xd73420 Objd73420::Functiond73420

<!-- tags: wall/register-schedule -->

- Function: 0xd73420 Objd73420::Functiond73420
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 135/981 (aligned_matching_bytes)
- Attempts: 9

## What differed

The size agrees for one form, but dispatch uses a saved table address and the custom formatter gets a different temporary.

## Spellings tried that did not help

Tried a copied token range, width parsing, an integer switch formatter and separate handling of the separator and base.

## Spelling that fixed it

Unsolved. An outer token variable and an inline factory context may change what spans the token loop.
