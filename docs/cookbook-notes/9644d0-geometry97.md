# 0x9644d0 Obj9644d0::Obj9644d0

<!-- tags: wall/register-schedule -->

- Function: 0x9644d0 Obj9644d0::Obj9644d0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 771/1179 (aligned_matching_bytes)
- Attempts: 5

## What differed

The compiler combines two resource requests into one argument slot. One file reference is unbound.

## Spellings tried that did not help

Used the shared menu and colors, then compared by-value requests, scoped settings and separate request variables.

## Spelling that fixed it

Unsolved. The request type may require separate construction at each call site.
