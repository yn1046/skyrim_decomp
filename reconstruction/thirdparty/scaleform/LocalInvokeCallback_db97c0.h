// Source exposure: mixed (the pinned image listing; CrashLogger PDB names; CommonLibSSE-NG declarations; an FO4 sibling body named below by the origin check, not opened).
// Code origin: original reconstruction from the pinned image listing; the script call and the function reference follow the merged thirdparty/scaleform/ScriptCall_d364b0.h (CC0-1.0).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142060000_5_o2.cpp:185 resembles GASRefCountBase::AddRef (found by the origin check; not opened while drafting; nothing was adapted from it; CC0-1.0)
// Adapted bodies: FunctionReference, ScriptCall and their functions from ScriptCall_d364b0.h, FunctionReference::Init and FunctionReference::Invoke from GASObject_d14b40.h (MIT), GASRefCountBase from GASFnCall_d0c840.h (MIT); all in thirdparty/scaleform
// LocalInvokeCallback, LocalInvokeCallback::Invoke: CRASHLOGGER_PDB(59818@2026.10.24); there a local class of GASAsBroadcaster::BroadcastMessage
// GASEnvironment, GASObject, GASObjectInterface, GASRefCountBase, GASRefCountBase::refCount, ~GASObjectInterface: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// GASValue, GASValue::~GASValue: CRASHLOGGER_PDB(59818@2026.10.24)
// FunctionReference, ScriptCallBase, ScriptCall, FunctionObject: GUESS(low) STANDIN; ScriptCall is the class whose destructor is the merged 0xcf3380; all are declared again because GASObject_d14b40.h has the object interface as a member of GASObject, and for the reasons given at the classes
// Type, kUndefined, type, IsBaseClass, proto, kCountMask, kKeptBits, AddRef, Release, ReleaseInternal_cf6c80, kFrameNotOwned, kFunctionNotOwned, Init, FunctionReference::Invoke, FunctionObject::Invoke, function, scope, flags, result, thisObject, environment, argCount, firstArg: GUESS(low)
// Slot00 to Slot0E, ObjectSlot03 to ObjectSlot08, FunctionSlot09, GASValue::unk08: GUESS(low); placeholders for functions and members that are not identified
// GASObjectInterface::unk08, GASRefCountBase::unk18, GASObject::unk38: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// a_function, a_flags, a_result, a_thisObject, a_environment, a_argCount, a_firstArg, a_call, a_scope, a_name: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class GASEnvironment;
class GASObject;
class ScriptCall;

// A script value. Partial: only what a call needs for its result.
class GASValue
{
public:
    enum Type : std::uint8_t
    {
        kUndefined = 0,
    };

    // Makes an undefined value.
    GASValue() : type(kUndefined) {}
    ~GASValue();  // callee at 0xd0be30

    Type          type;      // 00
    std::uint64_t unk08[3];  // 08
};
static_assert(sizeof(GASValue) == 0x20, "GASValue size");

// The part of a script object through which its members are reached. Declared again because the one in GASFnCall_d0c840.h
// gives slot 0F no result, and GASCFunctionObject_d170b0.h, which includes this header, tests it.
class GASObjectInterface
{
public:
    virtual ~GASObjectInterface();  // 00
    virtual void Slot01();          // 01
    virtual void Slot02();          // 02
    virtual void Slot03();          // 03
    virtual void Slot04();          // 04
    virtual void Slot05();          // 05
    virtual void Slot06();          // 06
    virtual void Slot07();          // 07
    virtual void Slot08();          // 08
    virtual void Slot09();          // 09
    virtual void Slot0A();          // 0A
    virtual void Slot0B();          // 0B
    virtual void Slot0C();          // 0C
    virtual void Slot0D();          // 0D
    virtual void Slot0E();          // 0E
    virtual bool IsBaseClass();     // 0F

    std::uint64_t unk08;  // 08
    GASObject*    proto;  // 10
};
static_assert(sizeof(GASObjectInterface) == 0x18, "GASObjectInterface size");

// Counts the references to a script object; the bits above the count belong to the collector.
class GASRefCountBase
{
public:
    static constexpr std::uint32_t kCountMask = 0x03FFFFFF;
    static constexpr std::uint32_t kKeptBits = 0x8FFFFFFF;

    virtual void Slot00();
    virtual void Slot01();
    virtual ~GASRefCountBase();

    // Takes one more reference.
    void AddRef() { refCount = (refCount + 1) & kKeptBits; }

    // Gives one reference back, unless the count is zero already.
    void Release()
    {
        if (refCount & kCountMask) {
            --refCount;
            ReleaseInternal_cf6c80();
        }
    }
    void ReleaseInternal_cf6c80();

    std::uint64_t unk08;     // 08
    std::uint32_t refCount;  // 10
    std::uint64_t unk18;     // 18
};
static_assert(sizeof(GASRefCountBase) == 0x20, "GASRefCountBase size");

// A script object.
class GASObject : public GASRefCountBase, public GASObjectInterface
{
public:
    virtual void ObjectSlot03();  // 03
    virtual void ObjectSlot04();  // 04
    virtual void ObjectSlot05();  // 05
    virtual void ObjectSlot06();  // 06
    virtual void ObjectSlot07();  // 07
    virtual void ObjectSlot08();  // 08

    std::uint64_t unk38[6];  // 38
};
static_assert(sizeof(GASObject) == 0x68, "GASObject size");

// A script function and the object with the variables around it. A flag for each says that the reference is not counted.
// Declared again because the one in ScriptCall_d364b0.h has neither Init nor Invoke, and the one in GASObject_d14b40.h
// leaves the scope to its owner.
class FunctionReference
{
public:
    static constexpr std::uint8_t kFrameNotOwned = 1;
    static constexpr std::uint8_t kFunctionNotOwned = 2;

    // Makes a reference to a function, or an empty one.
    FunctionReference(GASObject* a_function = nullptr) { Init(a_function); }
    // Gives back the references that are counted.
    // __forceinline: hot path: every script call ends with these steps, and the image has them in place in 0xdb97c0, in
    // 0xcf3380 and in 0xdc0b10; GASValueProperty_d0c220.h does the same. A plain destructor stays a call here.
    __forceinline ~FunctionReference()
    {
        if (!(flags & kFunctionNotOwned) && function) {
            function->Release();
        }
        function = nullptr;
        if (!(flags & kFrameNotOwned) && scope) {
            scope->Release();
        }
        scope = nullptr;
    }

    // Points at a function and counts the reference, unless the flags say otherwise.
    void Init(GASObject* a_function, std::uint8_t a_flags = 0)
    {
        flags = a_flags;
        function = a_function;
        if (!(flags & kFunctionNotOwned) && function) {
            function->AddRef();
        }
        scope = nullptr;
    }

    void Invoke(const ScriptCall& a_call, const char* a_name = nullptr) const;

    GASObject*   function;  // 00
    GASObject*   scope;     // 08
    std::uint8_t flags;     // 10
};
static_assert(sizeof(FunctionReference) == 0x18, "FunctionReference size");

// The base has nothing but its virtual table.
class ScriptCallBase
{
public:
    // Virtual so that a call can be destroyed through its base.
    virtual ~ScriptCallBase() {}
};

// What a function gets when it is called: its object, the place for the result and where its arguments are on the stack.
// Declared again because the one in ScriptCall_d364b0.h can only be made from a script value and has no destructor body.
class ScriptCall : public ScriptCallBase
{
public:
    // Starts without a function of its own.
    ScriptCall(GASValue* a_result, GASObjectInterface* a_thisObject, GASEnvironment* a_environment, std::uint32_t a_argCount, std::uint32_t a_firstArg) :
        result(a_result), thisObject(a_thisObject), environment(a_environment), argCount(a_argCount), firstArg(a_firstArg)
    {
    }
    // Gives back the function; the merged FunctionHoldercf3380_cf3380.cpp has this body at 0xcf3380.
    ~ScriptCall() override {}

    GASValue*           result;       // 08
    GASObjectInterface* thisObject;   // 10
    FunctionReference   function;     // 18, the function that the object itself is, if it is one
    GASEnvironment*     environment;  // 30
    std::uint32_t       argCount;     // 38
    std::uint32_t       firstArg;     // 3C
};
static_assert(sizeof(ScriptCall) == 0x40, "ScriptCall size");

// A script object that can be called.
class FunctionObject : public GASObject
{
public:
    virtual void FunctionSlot09();                                                          // 09
    virtual void Invoke(const ScriptCall& a_call, GASObject* a_scope, const char* a_name);  // 0A
};

// Calls the function with its scope.
inline void FunctionReference::Invoke(const ScriptCall& a_call, const char* a_name) const
{
    static_cast<FunctionObject*>(function)->Invoke(a_call, scope, a_name);
}

// Is asked to call the function of each listener of a broadcast.
class LocalInvokeCallback
{
public:
    // Calls one function with the arguments of the broadcast.
    virtual void Invoke(GASEnvironment* a_environment, GASObjectInterface* a_thisObject, const FunctionReference& a_function);  // 00, compared: 0xdb97c0

    std::uint32_t argCount;  // 08
    std::uint32_t firstArg;  // 0C
};
static_assert(sizeof(LocalInvokeCallback) == 0x10, "LocalInvokeCallback size");
