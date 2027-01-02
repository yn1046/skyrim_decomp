// Source exposure: mixed (the pinned image listing; CrashLogger PDB names and type names through the included headers).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1389c40 Function1389c40
// Adapted bodies: none.
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-gs.json
#include "FreeFunction_1389c40.h"

// Serializes the entry list into a JSON array of objects using JsonWriter1300540.
JsonWriter1300540 Function1389c40(const EntryList_1389c40* a_list)
{
    JsonWriter1300540 writer;
    BeginRootArray_1300d00(&writer);

    const Entry_1389c40* it = a_list->data;
    const Entry_1389c40* end = it + a_list->count;
    for (; it != end; ++it) {
        BeginObjectInArray_1301190(&writer);

        {
            const std::uint16_t val = it->field00;
            writer.Separate();
            writer.AddName(g_key1_1afe610);
            writer.Append(JsonText_1389c40(static_cast<std::int32_t>(val)).Get());
        }

        {
            const std::uint16_t val = it->field02;
            writer.Separate();
            writer.AddName(g_key2_1afe620);
            writer.Append(ToValue_1389c40(static_cast<std::int32_t>(val)).Get());
        }

        writer.BeginArray(g_key3_184215c);
        for (const std::uint16_t elem : it->arrayA) {
            AddUint16Element_1389a40(&writer, elem);
        }
        writer.EndArray();

        writer.BeginArray(g_key4_18443f4);
        for (const std::uint16_t elem : it->arrayB) {
            AddUint16Element_1389a40(&writer, elem);
        }
        writer.EndArray();

        writer.EndObject();
    }

    writer.EndArray();
    return writer;
}
