// Source exposure: mixed (the pinned image listing; the included headers reach headers that took function boundaries from CrashLogger's PDB, no name or layout here comes from it).
// Code origin: written from the pinned image listing; the parameters and the readers follow unmapped/support/FreeFunction_13fcb50.h, whose list reader makes items of this kind.
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: the set-up of the readers, from FreeFunction_13fcb50 in unmapped/support/FreeFunction_13fcb50.cpp
// ConvertItem_13fd100, a_json, a_value, a_state, a_message: GUESS(low)
// Text_1842b6c, Text_1afcda8, Text_1b0fa20, Text_1b0fa38: GUESS(low); texts named after their addresses
// Item13fcc30, text00, text60, textA8, unk8C8, unk8D0, Text_1b0f708: GUESS(low) STANDIN; declared in FreeFunction_13fcb50.h
// JsonReader, JsonErrorState, JsonErrorText, JsonDocument, name, nameLength, ReadUnsigned_1448b90, ReadOptional: GUESS(low) STANDIN; declared in JsonText.h
// JsonFieldExtractors1, Wrap13ee720, JsonDecode_137f030, Owner1447fc0, Function1447fc0, InlineText, Append, length, inlineText, heap, Clear: GUESS(low) STANDIN; declared in the included headers
#pragma once

#include <cstddef>
#include <cstdint>

#include "../wrappers/Owner1447fc0.h"
#include "FreeFunction_13fcb50.h"
#include "JsonText.h"

extern "C" {
extern const char Text_1842b6c[];  // the key of unk8D0
extern const char Text_1afcda8[];  // the key of textA8
extern const char Text_1b0fa20[];  // the name of the function, for its messages
extern const char Text_1b0fa38[];  // the key of text60
}

// Fills an item of a list in from a JSON object. The item keeps the key that the object is stored under.
void ConvertItem_13fd100(void* a_json, Item13fcc30* a_value, JsonErrorState* a_state, JsonErrorText* a_message);  // compared: 0x13fd100
