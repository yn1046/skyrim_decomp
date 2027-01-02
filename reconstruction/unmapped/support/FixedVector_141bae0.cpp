// Source exposure: mixed (CrashLogger PDB names through the included headers; the Fallout 4 sibling momusdigital/f4_decomp@ac7151ed through FixedVector_1404890.h; type names in the pinned image; the pinned image listing).
// Code origin: an instantiation of the erase of FixedVector_1404890.h, which is adapted from that sibling; the record follows TextRecord141af80 of unmapped/support/TextOrder141a1e0.h
// SPDX-License-Identifier: CC0-1.0
// 0x141bae0 bnet::impl::FixedVector<TextRecord141af80, 16, 1, 1, GrowthAllocator<TextRecord141af80>>::erase
// Adapted bodies: FixedVector::erase, in FixedVector_1404890.h and named there (CC0-1.0); the layout and the defaulted move of TextRecord141af80, from unmapped/support/TextOrder141a1e0.h (CC0-1.0)
#include "FixedVector_141bae0.h"

// Removes the records from the first up to the last one given and closes the gap.
template TextRecord141af80* Records141bae0::erase(TextRecord141af80*, TextRecord141af80*);
