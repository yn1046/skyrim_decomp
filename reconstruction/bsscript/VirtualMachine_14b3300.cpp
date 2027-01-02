// Source exposure: mixed (the pinned image listing and its run-time type information; community declarations; through the included merged headers also CrashLogger PDB names, 2013 map names, FO4 PDB hints and sibling sources).
// Code origin: original reconstruction from the pinned image listing over the included headers, except the bodies listed under Adapted bodies; names as labelled in the header.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// 0x14b3300 BSScript::Internal::VirtualMachine_14b3300::GetPropertyValue
// CI hash: 0x14b3300 ?GetPropertyValue@VirtualMachine_14b3300@Internal@BSScript@@UEAA_NAEAV?$BSTSmartPointer@VObject@BSScript@@@@PEBDAEAVVariable@3@@Z
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_005e0000_o2.cpp:27019 (AutoMemContext::AutoMemContext, through bscore/AutoMemContext.h; CC0-1.0)
// Adapted bodies: Function14b9360 and the constructor of PropertyTypeInfo from merged units of this repository, in the header and named there.
// Adapted bodies, run from the included headers: BSTSmartPointer, BSIntrusiveRefCounted::IncRef and DecRef (bsscript/BSTHashMap_14b0e40.h) and TypeInfo::GetUnmangledRawType, IsArray and IsLiteralArray (bsscript/ObjectTypeInfo_1492e00.h) from CharmedBaryon/CommonLibSSE-NG@b93280e (MIT); NonNullString (bsscript/BSTHashMap_14b0e40.h) from this repository; AutoMemContext::AutoMemContext (bscore/AutoMemContext.h) after momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_005e0000_o2.cpp:27019 (CC0-1.0).
// The constructor of AutoMemContext: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0); from the included bscore/AutoMemContext.h
#include "VirtualMachine_14b3300.h"

namespace BSScript
{
namespace Internal
{
// Calls the read function of a property of a script object; returns whether the call was queued.
bool VirtualMachine_14b3300::GetPropertyValue(BSTSmartPointer<Object>& a_obj, const char* a_propertyName, Variable& a_getVal)
{
    AutoMemContext context(kScriptGeneralContext);
    bool queued = false;
    if (a_obj) {
        BSTSmartPointer<ObjectTypeInfo> type;
        type = a_obj->type;
        PropertyTypeInfo property;
        BSTSmartPointer<ObjectTypeInfo> owner;
        if (!Function14b9360(this, type, a_propertyName, owner, property)) {
            char message[kMessageSize];
            const char* const typeName = type->name.value;
            FormatString(message, sizeof(message), missingPropertyMessage, typeName, a_propertyName);
            errorLogger->PostError(message, ErrorLogger::Severity::kError);
        } else if (property.permissions == kPropertyWriteOnly) {
            char message[kMessageSize];
            FormatString(message, sizeof(message), writeOnlyMessage, a_propertyName, type->name.value);
            errorLogger->PostError(message, ErrorLogger::Severity::kError);
        } else {
            queued = CallPropertyAccessor(true, a_obj, NonNullString(a_propertyName), ZeroFunctionArguments(), &a_getVal);
        }
    } else {
        char message[kMessageSize];
        FormatString(message, sizeof(message), unboundMessage14b3300, a_propertyName);
        errorLogger->PostError(message, ErrorLogger::Severity::kError);
    }
    return queued;
}
}
}
