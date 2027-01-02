# 0x4e48b0 Obj4e48b0::Function4e48b0

<!-- tags: wall/inlining -->

- Function: 0x4e48b0 Obj4e48b0::Function4e48b0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 323/1073 (aligned_matching_bytes)
- Attempts: 3

## What differed

The initial validity checks share a single register save path, and the new versus reopened node branches merge differently.

## Spellings tried that did not help

Expanded the source and target world or cell selection and tried both direct branching and a node state enum.

## Spelling that fixed it

Unsolved. The original may use a helper returning an insertion state and a node through an output reference.
