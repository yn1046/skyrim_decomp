# 0x5b4d40 Obj5b4d40::Function5b4d40

<!-- tags: wall/register-schedule -->

- Function: 0x5b4d40 Obj5b4d40::Function5b4d40
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 515/1165 (aligned_matching_bytes)
- Attempts: 4

## What differed

The temporary strings occupy different stack slots, with an extra copy path and unbound library references.

## Spellings tried that did not help

Copied the identifiers by value, used the shared array destructor helper and tested an explicit separator append.

## Spelling that fixed it

Unsolved. A known separator length or different string overload could account for the extra work.
