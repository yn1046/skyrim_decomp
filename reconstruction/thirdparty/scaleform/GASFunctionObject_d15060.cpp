// Source exposure: mixed (pinned image listing and shared headers with community declarations and sibling credits).
// Code origin: reconstruction with the script frame and cleanup adapted from the project headers named below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-noeh-root-includes.json
// 0xd15060 GASFunctionObject::Apply
// Adapted bodies: ScriptCall follows ScriptCall in thirdparty/scaleform/GASObject_d14b40.h (MIT) with the flag initialization of FunctionReference there.
// ScriptCall::~ScriptCall follows BoundFunction::~BoundFunction in thirdparty/scaleform/GASFnCall_d0c840.h (MIT).
// CI hash: 0xd15060 ?Apply@GASFunctionObject@@SAXAEBUScriptCall@@@Z
#include "GASFunctionObject_d15060.h"

// Invoke a script function with a replacement receiver and an optional argument array.
void GASFunctionObject::Apply(const ScriptCall& call)
{
    CollectedPtr<GASObject> object;
    CountedPtr<GFxASCharacter> character;
    GASObjectInterface* receiver = nullptr;
    int n = 0;
    call.result->SetUndefined();
    if (call.count >= 1) {
        receiver = call.Arg(0).ToObjectInterface_d0e5f0(call.env);
        if (receiver) {
            if (IsCharacterType(receiver->GetObjectType())) {
                character.Share(ToCharacter(receiver));
            } else {
                object.Share(static_cast<GASObject*>(receiver));
            }
        }
    }

    CollectedPtr<ScriptArray> array;
    if (call.count >= 2) {
        GASObject* obj = call.Arg(1).ToObject_d0e3b0(call.env);
        if (obj && obj->GetObjectType() == kObjectType_Array) {
            array.Share(static_cast<ScriptArray*>(obj));
            n = array->count;
            if (n > 0) {
                for (int i = n - 1; i >= 0; --i) {
                    call.env->stack.PushCopy(*array->items[i]);
                }
            }
        }
    }

    GASValue result;
    if (call.fn) {
        call.fn->Invoke(ScriptCall(&result, receiver, call.env, n, call.env->stack.TopIndex()), call.scope, nullptr);
    } else {
        // Without a bound function the native method is called on the function itself.
        CollectedPtr<GASFunctionObject> fn;
        fn.Share(static_cast<GASFunctionObject*>(call.receiver));
        fn->Invoke(ScriptCall(&result, receiver, call.env, n, call.env->stack.TopIndex()), nullptr, nullptr);
    }
    if (n > 0) {
        call.env->stack.PopItems(n);
    }
    *call.result = result;
}
