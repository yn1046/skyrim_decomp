// Source exposure: mixed (the pinned image listing; the included headers reach headers that took function boundaries from CrashLogger's PDB, no name or layout here comes from it).
// Code origin: written from the pinned image listing; the parameters and the readers follow unmapped/support/FreeFunction_13fcb50.h, whose list reader makes items of this kind.
// SPDX-License-Identifier: CC0-1.0
// 0x13fd100 ConvertItem_13fd100
// Adapted bodies: the set-up of the readers, from FreeFunction_13fcb50 in unmapped/support/FreeFunction_13fcb50.cpp
// Assign, a_text, a_source, a_length, times, numbers, texts, document: GUESS(low)
// The other names are as labelled in the header.
#include "FreeFunction_13fd100.h"

// Replaces a text by a copy of a_length characters.
inline void Assign(InlineText<char, 0x40>* a_text, const char* a_source, std::size_t a_length)
{
    a_text->length = 0;
    a_text->inlineText[0] = 0;
    a_text->heap.Clear();
    a_text->Append(a_source, a_length);
}

// Copies the key of the object, then reads a number, a text and a time. Without a key, or when one of the three cannot be
// read, the rest is left alone. The last text may be missing.
// guess: one reader for each kind of field, as in the function named above; the one for texts is not needed after
// the block. The merged FreeFunction_143a690.cpp and FreeFunction_1454bd0.cpp have a block of the same kind.
void ConvertItem_13fd100(void* a_json, Item13fcc30* a_value, JsonErrorState* a_state, JsonErrorText* a_message)
{
    JsonReader times = { Text_1b0fa20, a_json, a_state, a_message };
    JsonReader numbers = { Text_1b0fa20, a_json, a_state, a_message };
    {
        JsonReader texts = { Text_1b0fa20, a_json, a_state, a_message };
        const JsonDocument* const document = static_cast<const JsonDocument*>(a_json);
        if (document->nameLength == 0) {
            return;
        }
        Assign(&a_value->text00, document->name, document->nameLength);
        if (!ReadUnsigned_1448b90(&numbers, Text_1842b6c, &a_value->unk8D0, false, false) ||
            !JsonFieldExtractors1::Wrap13ee720(&texts, Text_1b0fa38, &a_value->text60, false, false) ||
            !Owner1447fc0::Function1447fc0(&times, Text_1b0f708, &a_value->unk8C8, false, false)) {
            return;
        }
    }
    ReadOptional(a_json, Text_1afcda8, &JsonDecode_137f030, &a_value->textA8);
}
