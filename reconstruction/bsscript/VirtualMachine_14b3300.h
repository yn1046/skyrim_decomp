// Source exposure: mixed (the pinned image listing and its run-time type information; community declarations; through the included merged headers also CrashLogger PDB names, 2013 map names, FO4 PDB hints and sibling sources).
// Code origin: original reconstruction from the pinned image listing over the included headers, except the bodies listed under Adapted bodies; names as labelled below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: Function14b9360 from this repository, copied from the merged unmapped/support/FreeFunction_14b9360.cpp (CC0-1.0) onto the included classes; the constructor of PropertyTypeInfo as the merged bsscript/PropertyTypeInfo_14d6740.cpp has it (MIT).
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_005e0000_o2.cpp:27019 (AutoMemContext::AutoMemContext, through bscore/AutoMemContext.h; CC0-1.0)
// Adapted bodies, run from the included headers: BSTSmartPointer, BSIntrusiveRefCounted::IncRef and DecRef (bsscript/BSTHashMap_14b0e40.h) and TypeInfo::GetUnmangledRawType, IsArray and IsLiteralArray (bsscript/ObjectTypeInfo_1492e00.h) from CharmedBaryon/CommonLibSSE-NG@b93280e (MIT); NonNullString (bsscript/BSTHashMap_14b0e40.h) from this repository; AutoMemContext::AutoMemContext (bscore/AutoMemContext.h) after momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_005e0000_o2.cpp:27019 (CC0-1.0).
// The constructor of AutoMemContext: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0); from the included bscore/AutoMemContext.h
// VirtualMachine_14b3300: GUESS(low) STANDIN; the VirtualMachine of the included header with an override that it does not declare
// ObjectTypeInfo_14b3300: GUESS(low) STANDIN; the ObjectTypeInfo of the included header with a method that it does not declare
// Function14b9360, a_vm, a_typeInfo, a_name, a_outOwner, a_outProp: GUESS(low); as in the merged unmapped/support/FreeFunction_14b9360.h
// GetProperty: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged bsscript/ObjectBindPolicy_9bd620.h
// VirtualMachine::GetPropertyValue, a_obj, a_propertyName, a_getVal: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// ZeroFunctionArguments: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// kPropertyWriteOnly, missingPropertyMessage, writeOnlyMessage, unboundMessage14b3300, a_searchParents, type, parent: GUESS(low)
#pragma once

#include "bsscript/PropertyTypeInfo_14d6740.h"
#include "bsscript/VirtualMachine_14bdbe0.h"

extern const char missingPropertyMessage[];  // data at 0x1b2a5f0
extern const char writeOnlyMessage[];        // data at 0x1b2a6d8
extern const char unboundMessage14b3300[];   // data at 0x1b2a718

// The permission value with which a property is reported as one that cannot be read.
constexpr std::uint32_t kPropertyWriteOnly = 2;

namespace BSScript
{
    // The arguments of a call that takes none.
    // NOTE: the merged bsscript/ZeroFunctionArguments.h cannot be included: it declares BSScrapArray as a class of its own, here it is an
    // alias (compiled together).
    class ZeroFunctionArguments : public IFunctionArguments
    {
    public:
        bool operator()(BSScrapArray<Variable>& a_args) const override;  // 01
    };

    // An unnamed property without a type, functions or a variable.
    inline PropertyTypeInfo::PropertyTypeInfo() :
        type(TypeInfo::kNone),
        permissions(0),
        autoVarIndex(kNoVariable),
        userFlags(0),
        docString(ClassTypeLeaf17eed0::QClassType())
    {
    }

    // Lets go of the two functions and the texts.
    inline PropertyTypeInfo::~PropertyTypeInfo() = default;

    // Takes over every member of another property.
    inline PropertyTypeInfo& PropertyTypeInfo::operator=(const PropertyTypeInfo& a_rhs) = default;

    // A script class with the method that looks up one of its properties by name. It adds no members.
    class ObjectTypeInfo_14b3300 : public ObjectTypeInfo
    {
    public:
        PropertyTypeInfo GetProperty(const BSFixedString& a_name, bool a_searchParents) const;  // callee at 0x1492270
    };
    static_assert(sizeof(ObjectTypeInfo_14b3300) == sizeof(ObjectTypeInfo), "the view adds no members");
}

// Finds a property in a class or one of its parents, and the class that has it; returns whether there is one.
// noinline: own body at 0x14b9360, compared by the merged unit unmapped/support/FreeFunction_14b9360.cpp; the image calls it out of line
__declspec(noinline) inline bool Function14b9360(void* a_vm, const BSTSmartPointer<BSScript::ObjectTypeInfo>& a_typeInfo, const char* a_name,
    BSTSmartPointer<BSScript::ObjectTypeInfo>& a_outOwner, BSScript::PropertyTypeInfo& a_outProp)
{
    if (a_typeInfo) {
        a_outProp = static_cast<const BSScript::ObjectTypeInfo_14b3300*>(a_typeInfo.get())->GetProperty(NonNullString(a_name), true);
        const BSScript::TypeInfo type = a_outProp.type;
        if (type.GetUnmangledRawType() == BSScript::TypeInfo::kNone) {
            BSTSmartPointer<BSScript::ObjectTypeInfo> parent;
            parent = a_typeInfo->parentTypeInfo;
            return Function14b9360(a_vm, parent, a_name, a_outOwner, a_outProp);
        }

        a_outOwner = a_typeInfo;
        return true;
    }

    return false;
}

namespace BSScript
{
    namespace Internal
    {
        // The script machine with the slot that reads a property. It adds no members.
        class VirtualMachine_14b3300 : public VirtualMachine_14bdbe0
        {
        public:
            bool GetPropertyValue(BSTSmartPointer<Object>& a_obj, const char* a_propertyName, Variable& a_getVal) override;  // 21, compared: 0x14b3300
        };
        static_assert(sizeof(VirtualMachine_14b3300) == sizeof(VirtualMachine), "the view adds no members");
    }
}
