// Source exposure: mixed (community headers, CrashLogger PDB names and Skyrim LE symbol map through the included headers; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing, in the shape of the merged GASPointProto::clone.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-gs-noeh.json
// 0xda5d60 ScriptRectangleClone
// rectangle, copy, values: GUESS(low)
// Adapted bodies: ScriptRectangleClone follows GASPointProto::clone of thirdparty/scaleform/GASPointProto_dad2b0.cpp (MIT, shaped there from the image listing); CollectedPtr::~CollectedPtr of GASFnCall_d0c840.h is shaped like CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/G/GPtr.h:77 (MIT)
#include "FreeFunction_da5d60.h"

// Returns a new rectangle with the same members x, y, width and height, which need not be numbers.
void ScriptRectangleClone(const GASFnCall& a_call)
{
    if (!a_call.CheckThisPtr_d0c840(kObjectType_Rectangle)) {
        a_call.ThisPtrError_d0dd80(g_className_1a2d4e8);
        return;
    }

    GASRectangleObject* rectangle = static_cast<GASRectangleObject*>(a_call.thisPtr);
    CollectedPtr<GASRectangleObject> copy(new (a_call.env->stringContext.globalContext->heap) RectangleObject_da9060(a_call.env));
    GASValue values[4];  // x, y, width and height
    rectangle->GetValues_da8f10(&a_call.env->stringContext, values);
    copy->SetValues_da9970(&a_call.env->stringContext, values);
    a_call.result->SetAsObject_d0d6d0(copy.get());
}
