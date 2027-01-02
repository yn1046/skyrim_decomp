# 0xcc27f0 TestGsk

<!-- tags: wall/constant, wall/control-flow, sibling/f3 -->

- Function: 0xcc27f0 TestGsk
- Label: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0)
- Outcome: fixed
- Cause: constant-folding
- Best score: 54.27% in the earlier record
- Attempts: 1 earlier give-up record, then 8 measured versions

## What differed

One constant: the type of a triangle shape is 3 in Skyrim and 4 in Fallout 3. Joining the two branches that report the pair
also changed the registers.

## Spellings tried that did not help

- The distance first, then one test of the status or the distance.
- One condition with the distance written inside it.

## Spelling that fixed it

Keep the statement order of Fallout 3, with the report in two branches. Use the solver, shape and cache types and the recipe
of the merged test next to it, `unmapped/support/Convex_cc25c0.cpp`. Its vertex arrays are real `__m128` values.
