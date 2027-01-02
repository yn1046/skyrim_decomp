# 0xc3a380 Objc3a380::Functionc3a380

<!-- tags: wall/register-schedule -->

- Function: 0xc3a380 Objc3a380::Functionc3a380
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 915/997 (aligned_matching_bytes)
- Attempts: 10

## What differed

915/997 aligned. The translation and cross product use different registers, with an extra store of the unscaled normal.

## Spellings tried that did not help

Chained moment initialization, used fast floating point, retained the normal's first coordinate and passed the triangle by value to a helper.

## Spelling that fixed it

Unsolved. The normal may be normalized within the same vector helper before being exposed to face integration.
