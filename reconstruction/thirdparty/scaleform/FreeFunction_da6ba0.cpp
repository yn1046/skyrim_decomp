// Source exposure: mixed (community headers, CrashLogger PDB names and Skyrim LE symbol map through the included headers; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the script declarations are the included ones.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-gs-noeh.json
// 0xda6ba0 ScriptRectangleIntersects
// intersects, rectangle, object, numbers, values, other, common: GUESS(low)
// Adapted bodies: none
#include "FreeFunction_da6ba0.h"

// Tells whether this rectangle and the argument have a part in common that has a width and a height. Without an object argument the answer is false.
void ScriptRectangleIntersects(const GASFnCall& a_call)
{
    if (!a_call.CheckThisPtr_d0c840(kObjectType_Rectangle)) {
        a_call.ThisPtrError_d0dd80(g_className_1a2d4e8);
        return;
    }

    bool intersects = false;
    GASRectangleObject* rectangle = static_cast<GASRectangleObject*>(a_call.thisPtr);
    if (a_call.argCount > 0) {
        GASObject* object = a_call.Arg(0).ToObject_d0e3b0(a_call.env);
        if (object) {
            RectOverlap_da68b0 numbers;
            GASValue values[4];  // x, y, width and height of the argument
            rectangle->GetNumbers_da8cf0(a_call.env, &numbers);
            GetRectangleValuesda8620(a_call.env, object, values);
            RectOverlap_da68b0 other;
            other.SetRect(
                values[0].ToNumber_d0e090(a_call.env),
                values[1].ToNumber_d0e090(a_call.env),
                Size_da6250(values[2].ToNumber_d0e090(a_call.env), values[3].ToNumber_d0e090(a_call.env)));
            RectOverlap_da68b0 common;
            numbers.Intersect(other, &common);
            intersects = common.HasArea();
        }
    }
    a_call.result->SetBoolean(intersects);
}
