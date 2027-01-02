// Source exposure: mixed (the pinned image listing; CrashLogger PDB names; CommonLibSSE-NG declarations, through the included header).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-noeh.json
// 0xd170b0 GASCFunctionObject::Invoke
// Adapted bodies: none
// object, call: GUESS(low)
#include "GASCFunctionObject_d170b0.h"

// Calls the native function, if there is one. A call through the base class gets a new call object with the same arguments
// and the real object, and the prototype that was put aside for it is put back afterwards. Scope and name are not used.
void GASCFunctionObject::Invoke(const ScriptCall& a_call, GASObject*, const char*)
{
    if (!nativeFunction) {
        return;
    }

    GASObjectInterface* const object = a_call.thisObject;
    if (object && object->IsBaseClass()) {
        ScriptCall call(a_call.result, static_cast<GASBaseClassObject*>(object)->thisObject, a_call.environment, a_call.argCount, a_call.firstArg);
        nativeFunction(call);
        static_cast<GASBaseClassObject*>(object)->RestorePrototype();
    } else {
        nativeFunction(a_call);
    }
}
