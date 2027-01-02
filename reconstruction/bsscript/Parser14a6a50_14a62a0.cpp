// Source exposure: mixed (community declarations through the included headers; the public Fallout 4 sibling decompilation; the pinned image listing; through the included headers, the sources they name).
// Code origin: original reconstruction from the pinned image listing; the flags structure and the branches that read it are adapted from the cited sibling.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// 0x14a62a0 Parser14a6a50::ReadProperty
// CI hash: 0x14a62a0 ?ReadProperty@Parser14a6a50@@QEAA_NAEAVBSFixedString@@AEAPEAUScriptProperty14db4f0@@@Z
// Adapted bodies: Parser14a6a50::ReadProperty, in part (the flags structure and its branches), from momusdigital/f4_decomp@ac7151ed src/f4global/f4g_142722fe0.cpp:115 (CC0-1.0); BSStorage::ReadValue and ByteOrder::Swap run from bscore/BSStorage.h and bscore/ByteOrder.h, credited there.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_142722fe0.cpp:115
// The adapted part: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
#include "Parser14a6a50_14a62a0.h"

// Reads the text that documents a property, or skips it when the loader does not keep such texts.
static inline bool ReadDocString(Parser14a6a50& a_parser, BSFixedString& a_out)
{
    if ((a_parser.unk32 & Parser14a6a50::kBoth) == Parser14a6a50::kBoth) {
        return a_parser.stringTable.ReadDocString(a_parser.source, a_out);
    }
    const bool read = a_parser.stringTable.SkipString(a_parser.source);
    a_out = ClassTypeLeaf17eed0::QClassType();
    return read;
}

// Reads one property of a script class. Each failure is logged; the new property is handed out on the scrap heap.
bool Parser14a6a50::ReadProperty(BSFixedString& a_name, ScriptProperty14db4f0*& a_out)
{
    ScriptProperty14db4f0 property;
    bool ok = true;
    PropertyFlags flags;

    if (!stringTable.ReadString(source, a_name)) {
        errorLogger->Report(source->GetName(), g_errPropertyName_14a62a0, kFatal);
        ok = false;
    } else if (!stringTable.ReadString(source, property.typeName)) {
        errorLogger->Report(source->GetName(), g_errPropertyType_14a62a0, kFatal);
        ok = false;
    } else {
        if (!ReadDocString(*this, property.docString)) {
            errorLogger->Report(source->GetName(), g_errPropertyDoc_14a62a0, kFatal);
            ok = false;
        } else if (source->ReadValue(property.userFlags) != BSStorageDefs::ErrorCode::kNone) {
            errorLogger->Report(source->GetName(), g_errPropertyUserFlags_14a62a0, kFatal);
            ok = false;
        } else if (source->ReadValue(flags) != BSStorageDefs::ErrorCode::kNone) {
            errorLogger->Report(source->GetName(), g_errPropertyFlags_14a62a0, kFatal);
            ok = false;
        } else {
            const std::uint8_t readable = flags.bits & PropertyFlags::kRead;
            std::uint8_t writable;
            if (readable) {
                writable = flags.bits & PropertyFlags::kWrite;
                property.access = writable ? ScriptProperty14db4f0::kReadWrite : ScriptProperty14db4f0::kRead;
            } else if ((writable = flags.bits & PropertyFlags::kWrite) != 0) {
                property.access = ScriptProperty14db4f0::kWrite;
            } else {
                errorLogger->Report(source->GetName(), g_errPropertyInvalidFlags_14a62a0, kFatal);
                ok = false;
            }
            if (ok) {
                if (flags.bits & PropertyFlags::kAuto) {
                    if (!stringTable.ReadString(source, property.variableName)) {
                        errorLogger->Report(source->GetName(), g_errPropertyAutoVar_14a62a0, kFatal);
                        ok = false;
                    }
                } else {
                    if (readable) {
                        ok = Function14a6a50(a_name.value, property.readFunction) && property.readFunction;
                        if (ok) {
                            property.readFunction->functionType = kGetFunction;
                        }
                    }
                    // NOTE: original: this answer replaces the one for the function that reads, also when that one failed.
                    if (writable) {
                        ok = Function14a6a50(a_name.value, property.writeFunction) && property.writeFunction;
                        if (ok) {
                            property.writeFunction->functionType = kSetFunction;
                        }
                    }
                }
            }
        }
    }

    if (ok) {
        a_out = new ScriptProperty14db4f0();
        a_out->Swap(property);
    } else {
        a_out = nullptr;
    }
    return ok;
}
