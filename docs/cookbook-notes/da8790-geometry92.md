# 0xda8790 Objda8790::GetMemberRaw

<!-- tags: wall/register-schedule -->

- Function: 0xda8790 Objda8790::GetMemberRaw
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 901/1114 (aligned_matching_bytes)
- Attempts: 8

## What differed

At 901/1114 the first number and rectangle share the same stack order as later edges, merging an extra assignment tail.

## Spellings tried that did not help

Used a virtual Rectangle member, shared point owners and short property comparisons after extern names failed.

## Spelling that fixed it

Unsolved. Different temporary lifetimes may separate the first scalar result from the next three, which share a return path.
