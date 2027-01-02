// Source exposure: mixed (the Fallout 4 sibling decompilation, read but not used; merged units; community headers; the pinned image listing).
// Code origin: original, modelled on the merged Sizing::mpSizer::AddSpace and Insert; checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// 0x15f9ba0 Sizing::mpSizer::Add
// Adapted bodies: none
#include "SizerItem_15f9ba0.h"

namespace Sizing
{
    // Adds an element after the items that the sizer already lays out.
    void mpSizer::Add(UI_element* a_element, std::int32_t a_proportion, std::uint32_t a_flags,
        std::int32_t a_border)
    {
        items.push_back(new SizerItem(*this, *a_element, a_proportion, a_flags, a_border));
    }
}
