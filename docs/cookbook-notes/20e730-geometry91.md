# 0x20e730 Obj20e730::Obj20e730

<!-- tags: wall/register-schedule -->

- Function: 0x20e730 Obj20e730::Obj20e730
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 445/1010 (aligned_matching_bytes)
- Attempts: 7

## What differed

Stream release remains a separate call and flag updates differ during setup and teardown.

## Spellings tried that did not help

Built a resource constructor with a pooled name, a scratch index and explicit release of retained stream references.

## Spelling that fixed it

Unsolved. The size of the reference decrement helper may prevent inlining at both cleanup sites.
