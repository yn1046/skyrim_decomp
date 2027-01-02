# 0x6b1290 Actor::PostChangeAnimationManager

<!-- tags: wall/register-schedule, abi/virtual -->

- Function: 0x6b1290 Actor::PostChangeAnimationManager
- Label: CRASHLOGGER_PDB(59818@2026.10.24)
- Outcome: fixed
- Cause: register-allocation
- Best score: 303/303
- Attempts: one earlier give-up record

## What differed

Every instruction agreed, but two saved registers were swapped.

## Spellings tried that did not help

- An override through the second base.
- Inline helpers that detach the graph and take a raw or a counted pointer.

## Spelling that fixed it

Give the locked walk over the active graph a small visitor object that holds the actor, `RemoveAnimEventSinksVisitor`. The
neighbours 0x6a6cb0 and 0x6ae5c0 use the same kind of walk.
