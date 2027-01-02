# 0x8db320 CombatPathRequestHover::CombatPathRequestHover

<!-- tags: wall/register-schedule, construct/constructor -->

- Function: 0x8db320 CombatPathRequestHover::CombatPathRequestHover
- Label: EXE_RTTI
- Outcome: fixed
- Cause: register-allocation
- Best score: 327/327
- Attempts: two earlier give-up records

## What differed

The source and the destination of the copy had exchanged registers.

## Spellings tried that did not help

- A copy constructor with a written-out copy of each element.
- Other layouts of the element, and the append written inside the loop.

## Spelling that fixed it

The function is no copy constructor. It makes an array on the heap from one in scrap memory, with the converting constructor that
the merged bscore/BSTArray_ce0a20.h already has.

```cpp
goals(a_goals)
```
