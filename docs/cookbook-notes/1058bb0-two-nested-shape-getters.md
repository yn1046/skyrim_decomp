# 0x1058bb0 bhkRigidBody::GetAabbWorldspace

<!-- tags: wall/control-flow, wall/inlining, sibling/f3 -->

- Function: 0x1058bb0 bhkRigidBody::GetAabbWorldspace
- Label: CRASHLOGGER_PDB(59818@2026.10.24)
- Outcome: fixed
- Cause: branch-layout
- Best score: 80.0% in the best earlier record
- Attempts: 4 earlier give-up records, then 18 measured versions

## What differed

The test of the shape after the path without collision data, and the registers around it. The original also takes the
address of the transform once, before that test.

## Spellings tried that did not help

- Reading the member directly in a conditional, in the function or in one getter.
- Setting the shape to null first and then using `if`, or exchanging the two branches.
- A helper that returns `bool`, or one that holds both branches.
- Other recipes.

## Spelling that fixed it

Two nested inline getters: the outer one gets the collision data, the inner one reads the shape. This follows the Fallout 3
code, whose outer getter calls the getter of a pointer class.

```cpp
const hkpLinkedCollidable* collidable = a_body->GetCollidable();
return collidable ? GetShape(collidable) : nullptr;
```
