# 0xb49a00 Objb49a00::Functionb49a00

<!-- tags: wall/register-schedule -->

- Function: 0xb49a00 Objb49a00::Functionb49a00
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 346/1012 (aligned_matching_bytes)
- Attempts: 6

## What differed

346/1012 aligned. The range outputs occupy different stack slots and the compiler reloads the upper cell limits inside the grid traversal.

## Spellings tried that did not help

Used the shared height field and range helper, two triangle keys per cell, two edge scans and local vertical limits.

## Spelling that fixed it

Unsolved. Escaping range outputs may hinder loop invariant motion. Caching the upper limits changed the frame layout but did not improve alignment.
