# 0x863ac0 CombatThreat::PredictPath

<!-- tags: wall/register-schedule -->

- Function: 0x863ac0 CombatThreat::PredictPath
- Label: CRASHLOGGER_PDB(59818@2026.10.24)
- Outcome: fixed
- Cause: register-allocation
- Best score: 1147/1147 (aligned_matching_bytes)
- Attempts: 7

## What differed

At 1070/1147 the velocity components used different registers and the sphere tag was loaded ahead of the center coordinates.

## Spellings tried that did not help

Built the moving shapes from separate cone, capsule and sphere temporaries. Scalar-first point scaling improved the motion code but left the sphere mismatch.

## Spelling that fixed it

Build the swept sphere directly from center, radius and displacement. The moving cone and capsule take an existing shape and displacement.
