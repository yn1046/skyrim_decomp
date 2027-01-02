# 0x6b5880 Actor::DoGetCurrentMaxSpeeds

<!-- tags: wall/register-schedule, wall/inlining, sibling/fo4 -->

- Function: 0x6b5880 Actor::DoGetCurrentMaxSpeeds
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: register-allocation
- Best score: 355/355
- Attempts: more than 30 forms in the earlier give-up records; the later session started from the merged 0x6ae740

## What differed

Only registers, mainly in the loop that copies the fallback speeds.

## Spellings tried that did not help

- Other forms of the copy: nested loops, member and free helpers, other counter types.
- Other forms of the tests for the race and the process.
- An early `return true` when the process has cached speeds.

## Spelling that fixed it

The second half of the function is the body of the merged 0x6ae740, inlined. Put that body in an inline member that
both functions call, and keep the answer of both steps in one variable instead of returning early:

```cpp
bool found = currentProcess && currentProcess->GetCachedMovementSpeeds(arSpeeds);
if (!found) {
    found = FindMaxSpeeds(arSpeeds);
}
return found;
```
