// Source exposure: mixed (community headers, CrashLogger PDB names and Skyrim LE symbol map through the included headers; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the script declarations are the included ones.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-gs-noeh.json
// 0xda68b0 ScriptRectangleIntersection
// common, rectangle, object, numbers, values, other, result: GUESS(low)
// Adapted bodies: CollectedPtr::~CollectedPtr of GASFnCall_d0c840.h is shaped like CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/G/GPtr.h:77 (MIT)
#include "FreeFunction_da68b0.h"

// Returns a new rectangle with the part that this rectangle and the argument have in common. It is all zero without an object argument or when that part has no width or no height.
void ScriptRectangleIntersection(const GASFnCall& a_call)
{
    RectOverlap_da68b0 common;
    if (!a_call.CheckThisPtr_d0c840(kObjectType_Rectangle)) {
        a_call.ThisPtrError_d0dd80(g_className_1a2d4e8);
        return;
    }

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
            numbers.Intersect(other, &common);
            if (!common.HasArea()) {
                common.Clear();
            }
        }
    }
    CollectedPtr<GASRectangleObject> result(new (a_call.env->stringContext.globalContext->heap) RectangleObject_da9060(a_call.env));
    result->SetNumbers_da9780(a_call.env, common);
    a_call.result->SetAsObject_d0d6d0(result.get());
}
