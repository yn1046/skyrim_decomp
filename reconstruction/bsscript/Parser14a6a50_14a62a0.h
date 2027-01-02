// Source exposure: mixed (community declarations through the included headers; the public Fallout 4 sibling decompilation; the pinned image listing; through the included headers, the sources they name).
// Code origin: original reconstruction from the pinned image listing; the flags structure and the branches that read it are adapted from the cited sibling.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: Parser14a6a50::ReadProperty, in part (the flags structure and its branches), from momusdigital/f4_decomp@ac7151ed src/f4global/f4g_142722fe0.cpp:115 (CC0-1.0); BSStorage::ReadValue and ByteOrder::Swap run from bscore/BSStorage.h and bscore/ByteOrder.h, credited there.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_142722fe0.cpp:115
// PropertyFlags, bits, Parser14a6a50::ReadProperty: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); CompiledScriptLoader::ReadProperty there; its flags are Read, Write and Auto
// kRead, kWrite, kAuto, PropertyFunctionType, kGetFunction, kSetFunction, ReadDocString: GUESS(low)
// kFatal: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); from ErrorLogger::Severity
// g_errPropertyName_14a62a0, g_errPropertyType_14a62a0, g_errPropertyDoc_14a62a0, g_errPropertyUserFlags_14a62a0, g_errPropertyFlags_14a62a0, g_errPropertyInvalidFlags_14a62a0, g_errPropertyAutoVar_14a62a0: GUESS(low)
// a_parser, a_out, a_name, property, flags, readable, writable, read, ok: GUESS(low)
#pragma once

#include "ScriptProperty14db4f0.h"
#include "../unmapped/support/FreeFunction_14a6a50.h"

extern const char g_errPropertyName_14a62a0[];          // data at 0x1b26580
extern const char g_errPropertyType_14a62a0[];          // data at 0x1b265a8
extern const char g_errPropertyDoc_14a62a0[];           // data at 0x1b265d0
extern const char g_errPropertyUserFlags_14a62a0[];     // data at 0x1b26600
extern const char g_errPropertyFlags_14a62a0[];         // data at 0x1b26630
extern const char g_errPropertyInvalidFlags_14a62a0[];  // data at 0x1b26660
extern const char g_errPropertyAutoVar_14a62a0[];       // data at 0x1b266a8

// What the flags byte of a property says.
struct PropertyFlags
{
    enum : std::uint8_t
    {
        kRead = 1,
        kWrite = 2,
        kAuto = 4,
    };

    std::uint8_t bits;  // 00
};

// The kind a function of a property gets.
enum PropertyFunctionType : std::uint32_t
{
    kGetFunction = 1,
    kSetFunction = 2,
};

// The level of the reports below.
constexpr std::uint32_t kFatal = 3;
