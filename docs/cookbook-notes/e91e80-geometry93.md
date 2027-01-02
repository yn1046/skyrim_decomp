# 0xe91e80 Obje91e80::Functione91e80

<!-- tags: construct/loop -->

- Function: 0xe91e80 Obje91e80::Functione91e80
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 749/974 (aligned_matching_bytes)
- Attempts: 9

## What differed

At 749/974 the histogram loops count down the remaining span rather than advancing each lower endpoint until it reaches the upper one.

## Spellings tried that did not help

Counted crossings in two 64-bin histograms using paged contours, rounded endpoints, and a quarter turn when the x total is smaller.

## Spelling that fixed it

Unsolved. The optimizer turns independent min and max bounds into a trip count. A conditional swap instead caused vectorization.
