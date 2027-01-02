// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; CrashLogger PDB names; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1404c0000_1_f4_mbstarray.cpp:9 (BGSStandardSoundDef::LoadSound, AppendSoundFile), :26 (TESCondition::operator new)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141b70000_4_f4.cpp:11 (BSResource::ID::ID, the copy constructor)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1404c0000_2_f2.cpp:36 (BSResource::FileID::fileID), :41 (BSResource::FileID::setFileID)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_141c97610.cpp:79 (BSResource::PreparedName::PreparedName)
// BGSStandardSoundDef: EXE_RTTI
// BGSStandardSoundDef::LoadSound: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); declared in the included BGSStandardSoundDef_32c330.h; Load in the sibling
// PreparedName, cBuffer, pName: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// BSResource::PreparePath, g_soundFolder1806250: GUESS(low); the names that the merged skyrim_shared/refs/TESObjectREFR_2f6700.h gives them; PrepareName in the sibling
// kLoop, kEnvelopeFast, kEnvelopeSlow: CRASHLOGGER_PDB(59818@2026.10.24); there as values of the second byte
// SoundChunk, kCTDA, kANAM, kGNAM, kSNAM, kFNAM, kLNAM, kBNAM, kONAM, LengthFlag, kOldLoop, kOldEnvelopeFast, kOldEnvelopeSlow, kMaxPathLength, MoveFlag, AppendSoundFile: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

#include "skyrim_shared/audio/BGSStandardSoundDef_32c330.h"
#include "skyrim_shared/forms/FormIDStorage.h"
#include "skyrim_shared/forms/TESFile_38caf0.h"
#include "skyrim_shared/forms/TESFile_3a46d0.h"

// The most characters of a file path, with the end mark.
constexpr std::size_t kMaxPathLength = 260;

// The folder that holds all sound files.
extern const char g_soundFolder1806250[];  // data at 0x1806250

namespace BSResource
{
    // Writes a path into a buffer, with the folder in front when it is missing, and returns the result.
    const char* PreparePath(char* a_buffer, std::uint32_t a_size, const char* a_path, const char* a_folder);  // callee at 0xecdeb0

    // A file path that starts with the folder of its kind.
    struct PreparedName
    {
        // Builds the full path and keeps where it starts.
        PreparedName(const char* a_path, const char* a_folder) { pName = PreparePath(cBuffer, sizeof(cBuffer), a_path, a_folder); }

        char        cBuffer[kMaxPathLength];  // 000
        const char* pName;                    // 108
    };
}

// The subrecords of a sound: the four letters of the name as one number, the first letter in the low byte.
enum SoundChunk : std::int32_t
{
    kCTDA = 0x41445443,  // a condition
    kANAM = 0x4D414E41,  // the path of a sound file
    kGNAM = 0x4D414E47,  // the category
    kSNAM = 0x4D414E53,  // the alternate sound
    kFNAM = 0x4D414E46,  // the length characteristics, in the old numbering
    kLNAM = 0x4D414E4C,  // the length characteristics
    kBNAM = 0x4D414E42,  // the playback characteristics
    kONAM = 0x4D414E4F,  // the output model
};

// The flags among the length characteristics, and the places they had in older files.
enum LengthFlag : std::uint32_t
{
    kOldLoop = 1 << 4,
    kLoop = 1 << 11,
    kEnvelopeFast = 1 << 12,
    kEnvelopeSlow = 1 << 13,
    kOldEnvelopeFast = 1 << 25,
    kOldEnvelopeSlow = 1 << 26,
};

// Replaces a flag, when it is set, by another one.
inline void MoveFlag(std::uint32_t& a_flags, std::uint32_t a_from, std::uint32_t a_to)
{
    if (a_flags & a_from) {
        a_flags ^= a_from;
        a_flags |= a_to;
    }
}

// Puts one file at the end of a list of sound files.
// NOTE: original does not test whether the list could grow.
inline void AppendSoundFile(BSTArray<BSResource::ID>& a_files, const BSResource::ID& a_file)
{
    const std::uint32_t index = a_files.AddUninitialized(
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&a_files), a_files.QAllocSize(), sizeof(a_file));
    new (&a_files[index]) BSResource::ID(a_file);
}
