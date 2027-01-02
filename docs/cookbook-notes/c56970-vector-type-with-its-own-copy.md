# 0xc56970 hkpExtendedMeshShape::ShapesSubpart::ShapesSubpart

<!-- tags: construct/vector, construct/constructor, wall/register-schedule -->

- Function: 0xc56970 hkpExtendedMeshShape::ShapesSubpart::ShapesSubpart
- Label: GUESS(low)
- Outcome: fixed
- Cause: other
- Best score: 333/333
- Attempts: two earlier give-up records

## What differed

One instruction: the original stores the translation without requiring alignment, and a plain assignment gives an aligned store.

## Spellings tried that did not help

- `translation = a_translation;` and `translation(a_translation)` with `hkVector4`, and the assignment of `m_quad`: one instruction differs.
- `translation = a_translation;` with `hkVector4f`: two places differ.

## Spelling that fixed it

Set the translation in the initializer list, with a vector type whose copy constructor the compiler generates. The shared `hkVector4` has a hand-written one, which prevents this store; the merged `hkVector4f` does not.

```cpp
Subpart(kShapesSubpart),
translation(a_translation)
```
