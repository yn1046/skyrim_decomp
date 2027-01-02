# 0x22d5e0 Obj22d340::Function22d5e0

<!-- tags: wall/register-schedule, wall/inlining -->

- Function: 0x22d5e0 Obj22d340::Function22d5e0
- Label: GUESS(low)
- Outcome: fixed
- Cause: register-allocation
- Best score: 588/588
- Attempts: about 30 forms in the two earlier give-up records; the later session started from the merged 0x22d340

## What differed

The form and the owner of the inventory had exchanged registers, and one widening move stood in another place.

## Spellings tried that did not help

- A throwing allocation with global delete, the owner as a static parameter, another test at the entry.
- The actor base read through `GetOwnerNPC()`, which reads the owner a second time, with or without a local for the owner.

## Spelling that fixed it

Define the member that the merged Obj22d340.h declares, in the form of `Obj22d340::Expand`. Read the owner once into a local and
hand that local to a free helper, which `GetOwnerNPC()` now calls too.

```cpp
inline TESNPC* ActorBaseOf(TESObjectREFR* a_ref)
```
