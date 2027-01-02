# 0x8cdfe0 CombatPathUtilities::CreateGenericPath

<!-- tags: wall/register-schedule, construct/destructor, sibling/fo4 -->

- Function: 0x8cdfe0 CombatPathUtilities::CreateGenericPath
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: register-allocation
- Best score: 481/481
- Attempts: 3 measured forms in the earlier record; the later session started from the merged 0x8a5bc0

## What differed

The draft read the values of the temporary request again while the path was built; the original keeps them in registers.

## Spellings tried that did not help

- Direct reference counting in the copy of the goal, or a copy constructor for each counted member.
- A destructor of the goal that is only declared.

## Spelling that fixed it

Instantiate the merged template `CombatPathUtilities::CreateGenericPath` for the goal `CombatPathingGoalPolicySearchWander`, and let
the compiler see the body of the goal's destructor.
