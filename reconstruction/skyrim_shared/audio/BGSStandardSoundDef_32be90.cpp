// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; CrashLogger PDB names; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1404c0000_1_f4_mbstarray.cpp:9 (BGSStandardSoundDef::LoadSound, AppendSoundFile), :26 (TESCondition::operator new)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141b70000_4_f4.cpp:11 (BSResource::ID::ID, the copy constructor)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1404c0000_2_f2.cpp:36 (BSResource::FileID::fileID), :41 (BSResource::FileID::setFileID)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_141c97610.cpp:79 (BSResource::PreparedName::PreparedName)
// 0x32be90 BGSStandardSoundDef::LoadSound
// Adapted bodies: BGSStandardSoundDef::LoadSound (Load there), AppendSoundFile (BSTArray::Add there), BSResource::PreparedName::PreparedName, BSResource::ID::ID (the copy constructor), TESCondition::operator new, BSResource::FileID::fileID, BSResource::FileID::setFileID
#include "BGSStandardSoundDef_32be90.h"

// Loads the sound from its record in a plugin file, one subrecord at a time.
void BGSStandardSoundDef::LoadSound(TESFile* a_mod)
{
    while (const std::int32_t chunk = a_mod->GetCurrentSubRecordType()) {
        switch (chunk) {
        case kANAM: {
            char fileName[kMaxPathLength];
            if (a_mod->ReadData(fileName, sizeof(fileName))) {
                const BSResource::PreparedName path(fileName, g_soundFolder1806250);
                AppendSoundFile(soundFiles, BSResource::ID(path.pName));
            }
            break;
        }
        case kCTDA:
            if (!conditions) {
                conditions = new TESCondition();
            }
            conditions->Load(a_mod);
            break;
        case kGNAM:
        case kSNAM:
            BGSSoundDescriptor::LoadSound(a_mod);
            break;
        case kFNAM:
            ReadNumber(a_mod, lengthCharacteristics);
            MoveFlag(lengthCharacteristics, kOldLoop, kLoop);
            MoveFlag(lengthCharacteristics, kOldEnvelopeFast, kEnvelopeFast);
            MoveFlag(lengthCharacteristics, kOldEnvelopeSlow, kEnvelopeSlow);
            break;
        case kLNAM:
            ReadNumber(a_mod, lengthCharacteristics);
            break;
        case kBNAM:
            ReadNumbers(a_mod, soundCharacteristics.data);
            break;
        case kONAM: {
            // The output model is known only by its form ID until all forms are loaded.
            std::uint32_t outputID = 0;
            ReadNumber(a_mod, outputID);
            FormIDStorage::Store(outputModel, outputID);
            break;
        }
        }
        if (!a_mod->SeekNextSubrecord()) {
            break;
        }
    }
}
