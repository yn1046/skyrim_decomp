// Source exposure: mixed (pinned image listing and shared headers with community declarations and sibling credits).
// Code origin: reconstruction with the script frame and cleanup adapted from the project headers named below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// GASFunctionObject: STANDIN CRASHLOGGER_PDB(59818@2026.10.24); as in GASFunctionObject_d18720.h
// Apply, Arg, ScriptArray, ScriptCall, ToCharacter, FunctionSlot06, FunctionSlot07, FunctionSlot08, FunctionSlot09, Invoke: GUESS(low) STANDIN
// items, count, flags, index, result, receiver, env, n, first, call, object, character, array, obj, i, fn, scope: GUESS(low)
// GASRefCountBase, GASObject, GASValue, GASObjectInterface, GASEnvironment, GFxASCharacter, BoundFunction, CollectedPtr, CountedPtr, IsCharacterType, kObjectType_Array: from GFxSprite_d606c0.h and its includes
// FunctionHolderBasecf3380: from FunctionHoldercf3380_cf3380.h
// Adapted bodies: ScriptCall follows ScriptCall in thirdparty/scaleform/GASObject_d14b40.h (MIT) with the flag initialization of FunctionReference there.
// ScriptCall::~ScriptCall follows BoundFunction::~BoundFunction in thirdparty/scaleform/GASFnCall_d0c840.h (MIT).
#pragma once

#include "GFxSprite_d606c0.h"
#include "FunctionHoldercf3380_cf3380.h"

struct ScriptArray : GASObject
{
    std::uint64_t unk68;
    GASValue** items;  // 70
    int count;         // 78
};
static_assert(offsetof(ScriptArray, items) == 0x70, "array elements");

struct ScriptCall;

// FunctionObject in GASObject_d14b40.h also invokes a frame through slot 0A.
class GASFunctionObject : public GASObject
{
public:
    virtual void FunctionSlot06();
    virtual void FunctionSlot07();
    virtual void FunctionSlot08();
    virtual void FunctionSlot09();
    virtual void Invoke(const ScriptCall&, GASRefCountBase*, const char*);  // 0A

    static void Apply(const ScriptCall& call);
};

// A typed view of FunctionHoldercf3380. GASFnCall leaves the function and scope
// together in its unknown range at 0x18. Here the caller reads both of them.
struct ScriptCall : FunctionHolderBasecf3380
{
    // Attach the return slot, receiver and caller's argument stack.
    ScriptCall(GASValue* result, GASObjectInterface* receiver, GASEnvironment* env, int n, unsigned index) :
        result(result), receiver(receiver)
    {
        flags = 0;
        fn = nullptr;
        scope = nullptr;
        this->env = env;
        count = n;
        first = index;
    }

    // Drop the function before its scope. Releasing the scope may run script cleanup.
    ~ScriptCall() override
    {
        if (!(flags & BoundFunction::kBorrowedFunction) && fn) {
            fn->Release();
        }
        fn = nullptr;
        if (!(flags & BoundFunction::kBorrowedScope) && scope) {
            scope->Release();
        }
    }

    GASValue& Arg(unsigned) const;  // 0xd0c7f0

    GASValue* result;
    GASObjectInterface* receiver;
    GASFunctionObject* fn;
    GASRefCountBase* scope;
    std::uint8_t flags;
    GASEnvironment* env;
    int count;
    unsigned first;
};
static_assert(offsetof(ScriptCall, fn) == 0x18, "bound function");
static_assert(offsetof(ScriptCall, env) == 0x30, "caller environment");
static_assert(sizeof(ScriptCall) == 0x40, "script frame");

GFxASCharacter* ToCharacter(GASObjectInterface*);  // 0xd14730
