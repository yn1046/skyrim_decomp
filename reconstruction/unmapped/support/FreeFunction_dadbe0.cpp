// Source exposure: mixed (the Fallout 4 sibling decompilation, only through the merged String_cfdd30.h; community headers; CrashLogger PDB names; Skyrim LE symbol map; merged units; the pinned image listing).
// Code origin: original reconstruction checked against the pinned image, following the merged FormatRectangle of FreeFunction_da75e0.cpp
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-noeh.json
// 0xdadbe0 FormatPoint
// Adapted bodies: String_cfdd30::DataDesc::GetSize and DataDesc::Release, through String_cfdd30.h (momusdigital/f4_decomp@ac7151ed, CC0-1.0; the files are named in String_cfdd30.cpp)
#include "FreeFunction_dadbe0.h"

// Script function of the Point class: returns both coordinates as text, each with its name, in one pair of brackets.
void FormatPoint(const GASFnCall& a_call)
{
    if (!a_call.CheckThisPtr_d0c840(kObjectType_Point)) {
        a_call.ThisPtrError_d0dd80(g_className_1a2d4dc);
        return;
    }

    GASPointObject* point = static_cast<GASPointObject*>(a_call.thisPtr);
    if (!point) {
        return;
    }

    GASValue coordinates[2];
    GetPointValues(&a_call.env->stringContext, point, coordinates);

    constexpr std::int32_t kPrecision = 6;
    constexpr bool kForDebug = false;
    const ASConstString coordinateTexts[2] = {
        coordinates[0].ToString_d0ead0(a_call.env, kPrecision, kForDebug),
        coordinates[1].ToString_d0ead0(a_call.env, kPrecision, kForDebug)
    };

    FormatString_da75e0 text;
    text.AppendText(g_textXLabel, StringBuffer::kMeasure);
    text.AppendText(coordinateTexts[0].GetText(), StringBuffer::kMeasure);
    text.AppendText(g_textYLabel, StringBuffer::kMeasure);
    text.AppendText(coordinateTexts[1].GetText(), StringBuffer::kMeasure);
    text.AppendText(g_textCloseParen1b5a664, StringBuffer::kMeasure);

    GASStringManager* manager = a_call.env->stringContext.globalContext->stringManager;
    const auto* formatted = text.Descriptor();
    a_call.result->SetString(manager->CreateString(formatted->data, formatted->GetSize()));
}
