# 0xd0e690 Objd0e690::Functiond0e690

<!-- tags: wall/register-schedule -->

- Function: 0xd0e690 Objd0e690::Functiond0e690
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 303/965 (aligned_matching_bytes)
- Attempts: 6

## What differed

The object path comes before the name lookup. The text conversion holds an additional string reference while copying the result.

## Spellings tried that did not help

Tried a switch over script value kinds, a shared counted function reference and separate text and value conversions.

## Spelling that fixed it

Unsolved. The object case may use one local result across both return paths and construct the fallback straight from a string node.
