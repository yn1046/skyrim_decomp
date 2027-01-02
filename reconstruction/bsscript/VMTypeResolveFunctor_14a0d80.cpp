// Source exposure: mixed (community declarations and CrashLogger PDB names; the pinned image listing; sibling sources through the included merged headers and by name).
// Code origin: original reconstruction from the pinned image listing; names as labelled in the header
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: TypeInfo constructors (src/RE/T/TypeInfo.cpp:8 to :154) from CharmedBaryon/CommonLibSSE-NG@b93280e (MIT), through bsscript/ObjectTypeInfo_1492e00.h; BSTSmartPointer constructor, destructor and operator bool (include/RE/B/BSTSmartPointer.h) and BSIntrusiveRefCounted::DecRef (include/RE/B/BSIntrusiveRefCounted.h:19) from the same, through bsscript/BSTHashMap_14b0e40.h; the constructor of BSFixedStringCS from a text, from the merged bscore/BSFixedStringCS_14dd760.h.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141000000_d_f4.cpp:36 resembles BSIntrusiveRefCounted::DecRef (found by the origin check after drafting; not opened while drafting; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142790000_4_f4.cpp:215 (BSFixedStringCS; names only; CC0-1.0)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x14a0d80 BSScript::VMTypeResolveFunctor::Func1
// CI hash: 0x14a0d80 ?Func1@VMTypeResolveFunctor@BSScript@@UEAA_NAEBVBSFixedString@@AEAVTypeInfo@2@@Z
#include "VMTypeResolveFunctor_14a0d80.h"

// The type of a class, or of arrays of it.
static inline BSScript::TypeInfo MakeObjectType(const BSTSmartPointer<BSScript::ObjectTypeInfo>& a_object, bool a_isArray)
{
    if (a_isArray) {
        BSScript::TypeInfo type(a_object);
        type.address |= BSScript::TypeInfo::kObjectArrayFlag;
        return type;
    }
    return BSScript::TypeInfo(a_object);
}

// Turns a type name into a type: the built-in names give plain types, any other name the class of that name.
// Each branch names the type that it makes and then hands a copy out.
bool BSScript::VMTypeResolveFunctor::Func1(const BSFixedString& a_name, TypeInfo& a_typeOut)
{
    static const BSFixedStringCS noneName(g_defaultName_17f95a0);
    static const BSFixedStringCS stringName(g_stringName1b24740);
    static const BSFixedStringCS intName(g_intName1a70130);
    static const BSFixedStringCS floatName(g_floatName1b24748);
    static const BSFixedStringCS boolName(g_boolName1b24750);

    bool resolved = true;
    BSFixedStringCS typeName(a_name);
    const bool isArray = Function14ad440(a_name, typeName);
    if (typeName.value == noneName.value) {
        const TypeInfo& type = TypeInfo(TypeInfo::kNone);
        a_typeOut = type;
    } else if (typeName.value == stringName.value) {
        const TypeInfo& type = TypeInfo(isArray ? TypeInfo::kStringArray : TypeInfo::kString);
        a_typeOut = type;
    } else if (typeName.value == intName.value) {
        const TypeInfo& type = TypeInfo(isArray ? TypeInfo::kIntArray : TypeInfo::kInt);
        a_typeOut = type;
    } else if (typeName.value == floatName.value) {
        const TypeInfo& type = TypeInfo(isArray ? TypeInfo::kFloatArray : TypeInfo::kFloat);
        a_typeOut = type;
    } else if (typeName.value == boolName.value) {
        const TypeInfo& type = TypeInfo(isArray ? TypeInfo::kBoolArray : TypeInfo::kBool);
        a_typeOut = type;
    } else {
        BSTSmartPointer<ObjectTypeInfo> type;
        resolved = vm->GetScriptObjectType1(typeName, type) && type;
        if (resolved) {
            const TypeInfo& objectType = MakeObjectType(type, isArray);
            a_typeOut = objectType;
        } else {
            const TypeInfo& noType = TypeInfo(TypeInfo::kNone);
            a_typeOut = noType;
        }
    }
    return resolved;
}
