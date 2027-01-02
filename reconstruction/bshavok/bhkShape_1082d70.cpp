// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: the steps are those of the merged bshavok/bhkConvexTransformShape_10acb20.cpp; checked against the pinned image
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x1082d70 bhkShape::SaveBinary
// Adapted bodies: bhkShape::SaveBinary, from bhkConvexTransformShape::SaveBinary of bshavok/bhkConvexTransformShape_10acb20.cpp
#include "bhkShape_1082d70.h"

// Writes the shape's settings record with its current material, in the byte order of the file.
void bhkShape::SaveBinary(NiStream& a_stream)
{
    bool           created;
    bhkShapeCinfo* settings = GetOrCreateSettings(created);
    settings->materialID = materialID;

    if (SwapsBytes(a_stream)) {
        ByteOrder::Swap(settings->materialID);
    }
    bhkSerializable::SaveBinary(a_stream);

    // A record that existed before stays in use, so it goes back to the byte order of the machine.
    if (SwapsBytes(a_stream)) {
        ByteOrder::Swap(settings->materialID);
    }

    FreeSettingsIfCreated(created);
}
