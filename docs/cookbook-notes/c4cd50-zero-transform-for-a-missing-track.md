# 0xc4cd50 hkaSplineCompressedAnimation::SampleIndividualTransformTracks

<!-- tags: wall/control-flow, construct/vector -->

- Function: 0xc4cd50 hkaSplineCompressedAnimation::SampleIndividualTransformTracks
- Label: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT), the name of the slot in the base class
- Outcome: fixed
- Cause: branch-layout
- Best score: 635/635
- Attempts: one earlier give-up record

## What differed

The branch for a track number out of range, and the place of one subtraction when the block number is limited.

## Spellings tried that did not help

- The shared identity transform, an identity rotation, or a scale of one for the missing track.
- `memset` over the transform, and a default-constructed transform.
- The last block number passed to the helper that limits it.

## Spelling that fixed it

Use the recipe msvc-19.00.23918-o2-noeh-root-includes. A track out of range gets a transform of zeros, the scale included, and
each vector is assigned as a whole. The helper takes the number of blocks and computes the last one itself.
