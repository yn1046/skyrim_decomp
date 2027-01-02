// Source exposure: mixed (the pinned image listing; CrashLogger PDB names; CommonLibSSE-NG declarations, through the included header).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// GASCFunctionObject: CRASHLOGGER_PDB(59818@2026.10.24); declared again because the merged GASCFunctionObject.h, GASPrototypeBase.h and GASSharedObjectCtorFunction_dcc9a0.h declare its constructors but neither Invoke nor the native function
// GASBaseClassObject: GUESS(low) STANDIN; declared again because the merged GASBaseClassObject_d17660.h ends before thisObject
// RestorePrototype, ownPrototype, savedPrototype, thisObject, nativeFunction, a_call, a_scope, a_name: GUESS(low)
// ScriptCall, FunctionObject, GASObject, GASObjectInterface: from LocalInvokeCallback_db97c0.h, labelled there
#pragma once

#include "LocalInvokeCallback_db97c0.h"

// The object a function is called on when a script calls it through its base class.
class GASBaseClassObject : public GASObject
{
public:
    void RestorePrototype();  // callee at 0xd17660

    GASObject*          ownPrototype;    // 68
    GASObject*          savedPrototype;  // 70
    GASObjectInterface* thisObject;      // 78, the object that the function is to work on
};
static_assert(offsetof(GASBaseClassObject, thisObject) == 0x78, "GASBaseClassObject::thisObject offset");

// A native function that script code can call.
class GASCFunctionObject : public FunctionObject
{
public:
    void Invoke(const ScriptCall& a_call, GASObject* a_scope, const char* a_name) override;  // 0A, compared: 0xd170b0

    void (*nativeFunction)(const ScriptCall& a_call);  // 68
};
static_assert(offsetof(GASCFunctionObject, nativeFunction) == 0x68, "GASCFunctionObject::nativeFunction offset");
static_assert(sizeof(GASCFunctionObject) == 0x70, "GASCFunctionObject size");
