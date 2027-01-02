// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing; the Fallout 4 sibling decompilation).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: BGSStandardSoundDef::DoResolve, AppendRequest (append there), BSAudioMonitor::Request::Request, BSAudioMonitor::clamp, all from src/f4staging/f4blk_1404c0000_2_f2.cpp of the Fallout 4 sibling; TESCondition::operator new, and from the places named below BSResource::ID::ID (the copy constructor) and BSResource::ID::operator=
// From the pinned image instead: the order of the request's members, and its level as a 16-bit number (a float there)
// AppendRequest: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); the member append there
// Partial views of the descriptor, its bases and its resolution: the merged skyrim_shared/audio/BGSStandardSoundDef_32bcc0.h and bsaudio/BSAudioManager_ccd400.h declare the same classes without these members and with their own array classes.
// BSISoundDescriptor, BSIPlaybackCharacteristics, BGSSoundDescriptor, BGSStandardSoundDef, BGSSoundCategory, BGSSoundOutput, BSISoundOutputModel, BSISoundCategory, SoundPlaybackCharacteristics: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// category, soundFiles, soundCharacteristics, conditions, outputModel, lengthCharacteristics, unk54: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BGSStandardSoundDef::DoResolve, Resolution, BSResource::ID, uiSourceID, uiAlternateID, uiFlags, pPlayback, pOutput, pCategory, MonitorsA, BSAudioMonitor, Request, clamp: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// BGSAudioMonitors, QSmallRumbleMonitor, QBigRumbleMonitor: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// uiDir, gain: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// TESCondition::IsTrue: CRASHLOGGER_PDB(59818@2026.10.24)
// PlayerCharacter, TESObjectREFR: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// flags, type, id, level, a_id, a_level, a_gain, a_array, a_request, a_resolution, g_player3230778: GUESS(low)
// TESFile, InitSound, LoadSound: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); LoadSound gives a truth value there, the image sets none
// IsAudibleAt, a_distance: GUESS(low); after what the merged BGSStandardSoundDef_32c2d0.cpp does in this slot
// BSResource::ID::ID: CRASHLOGGER_PDB(59818@2026.10.24)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1404c0000_1_f4_mbstarray.cpp:26 (TESCondition::operator new)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141b70000_4_f4.cpp:11 (BSResource::ID::ID, the copy constructor)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1402c0000_b_f4_mbstarrayheap-bstarray.cpp:40 (BSResource::ID::operator=)
// BSResource::ID::operator=, TESCondition::TESCondition, TESCondition::operator new, TESCondition::Load: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// frequencyShift, frequencyVariance, priority, dbVariance, staticAttenuation, TESCondition::head, TESConditionItem: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// SoundPlaybackCharacteristics::Data, SwapBytes, data: GUESS(low)
// MemoryManager: from bscore/MemoryManager.h, labelled there
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdlib>

#include "bscore/BSTArray_3c39c0.h"
#include "bscore/MemoryManager.h"
#include "bssystem/FileID.h"
#include "skyrim_shared/forms/TESForm_3f2180.h"
#include "unmapped/support/FreeFunction_1b53a0.h"

class TESFile;
struct TESConditionItem;

// An object placed in the world.
class TESObjectREFR : public TESForm
{
};

// The player.
class PlayerCharacter : public TESObjectREFR
{
};

extern PlayerCharacter* g_player3230778;  // data at 0x3230778

// A list of conditions that are tested together.
class TESCondition
{
public:
    // Takes the memory from the engine heap.
    static void* operator new(std::size_t a_size) { return MemoryManager::Instance().Allocate(a_size, 0, false); }

    TESCondition();              // callee at 0x4a67f0
    void Load(TESFile* a_file);  // callee at 0x4a6870
    bool IsTrue(TESObjectREFR* a_actionRef, TESObjectREFR* a_targetRef) const;  // callee at 0x4a6e20

    TESConditionItem* head;  // 00
};
static_assert(sizeof(TESCondition) == 0x8, "TESCondition size");

namespace BGSAudioMonitors
{
    std::uint16_t QSmallRumbleMonitor();  // callee at 0x55a420
    std::uint16_t QBigRumbleMonitor();    // callee at 0x55a430
}

namespace BSResource
{
    // A file path, kept as the hashes of its name, extension and folder.
    struct ID : FileID
    {
        explicit ID(const char* a_path);  // callee at 0xed3e80

        // Names a file by the three hashes that a save holds.
        ID(std::uint32_t a_file, std::uint32_t a_ext, std::uint32_t a_dir) : FileID(a_file, a_ext), uiDir(a_dir) {}

        // Copies the three hashes one by one.
        ID(const ID& a_other)
        {
            uiFile = a_other.uiFile;
            uiExt = a_other.uiExt;
            uiDir = a_other.uiDir;
        }

        // Takes over the three hashes of another path; the two of the file itself go over as one number.
        ID& operator=(const ID& a_other)
        {
            uiDir = a_other.uiDir;
            setFileID(a_other.fileID());
            return *this;
        }

        std::uint32_t uiDir;  // 08
    };
}

// An effect that listens to playing sounds, such as the controller rumble.
class BSAudioMonitor
{
public:
    // Keeps a send level between silent and full.
    static float clamp(float a_gain)
    {
        const float low = a_gain > 0.0f ? a_gain : 0.0f;
        return low < 1.0f ? low : 1.0f;
    }

    // Asks for a sound to be sent to one monitor at a given level.
    struct Request
    {
        // Stores the level as a fraction of the largest 16-bit number.
        Request(std::uint16_t a_id, float a_level) :
            id(a_id),
            level(static_cast<std::uint16_t>(clamp(a_level) * 65535.0f))
        {}

        std::uint16_t id;     // 00
        std::uint16_t level;  // 02
    };
};

// The audio engine's view of an output model.
class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();  // 00

    std::uint32_t flags;  // 08
    std::uint32_t type;   // 0C
};

// The audio engine's view of a sound category.
class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();  // 00
};

// The form that says how a sound reaches the speakers.
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
};

// The form that groups sounds, such as music or voices.
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
};

// The audio engine's view of a sound that can be played.
class BSISoundDescriptor
{
public:
    // The audio engine's view of how a sound is played.
    class BSIPlaybackCharacteristics
    {
    public:
        virtual ~BSIPlaybackCharacteristics();  // 00
    };

    // The sound a descriptor resolves to.
    struct Resolution
    {
        BSResource::ID                             File;           // 00
        std::uint32_t                              uiSourceID;     // 0C
        std::uint32_t                              uiAlternateID;  // 10
        std::uint32_t                              uiFlags;        // 14
        const BSIPlaybackCharacteristics*          pPlayback;      // 18
        const BSISoundOutputModel*                 pOutput;        // 20
        const BSISoundCategory*                    pCategory;      // 28
        BSTSmallArray<BSAudioMonitor::Request, 2>  MonitorsA;      // 30
    };

    virtual ~BSISoundDescriptor();                             // 00
    virtual bool DoResolve(Resolution& a_resolution) const = 0;  // 01
    virtual bool IsAudibleAt(float a_distance);                // 02
};
static_assert(offsetof(BSISoundDescriptor::Resolution, MonitorsA) == 0x30, "Resolution::MonitorsA offset");

// Puts one request at the end of a resolution's monitor list.
inline void AppendRequest(BSTSmallArray<BSAudioMonitor::Request, 2>& a_array, const BSAudioMonitor::Request& a_request)
{
    const std::uint32_t index = a_array.AddUninitialized(
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<sizeof(BSAudioMonitor::Request) * 2>>(&a_array),
        a_array._capacity & 0x7FFFFFFF, sizeof(BSAudioMonitor::Request));
    a_array[index] = a_request;
}

// The part that all kinds of sound descriptors share.
class BGSSoundDescriptor : public BSISoundDescriptor
{
public:
    virtual void InitSound(TESForm* a_src);  // 03
    virtual void LoadSound(TESFile* a_mod);  // 04

    BGSSoundCategory* category;       // 08
    std::uint32_t     uiAlternateID;  // 10
};

// A sound that plays one of a list of files when its conditions hold.
class BGSStandardSoundDef : public BGSSoundDescriptor
{
public:
    // How this sound is played: pitch, priority and loudness.
    class SoundPlaybackCharacteristics : public BSIPlaybackCharacteristics
    {
    public:
        // The numbers that a plugin file keeps as one block.
        struct Data
        {
            // Turns the numbers of more than one byte around.
            void SwapBytes() { staticAttenuation = _byteswap_ushort(staticAttenuation); }

            std::uint8_t  frequencyShift;     // 00
            std::uint8_t  frequencyVariance;  // 01
            std::uint8_t  priority;           // 02
            std::uint8_t  dbVariance;         // 03
            std::uint16_t staticAttenuation;  // 04
        };
        static_assert(sizeof(Data) == 0x6, "SoundPlaybackCharacteristics::Data size");

        Data data;  // 08
    };

    bool DoResolve(Resolution& a_resolution) const override;  // compared: 0x32c330
    void LoadSound(TESFile* a_mod) override;                  // compared: 0x32be90

    BSTArray<BSResource::ID>     soundFiles;             // 18
    SoundPlaybackCharacteristics soundCharacteristics;   // 30
    TESCondition*                conditions;             // 40
    BGSSoundOutput*              outputModel;            // 48
    std::uint32_t                lengthCharacteristics;  // 50
    mutable std::uint32_t        unk54;                  // 54
};
static_assert(offsetof(BGSStandardSoundDef, soundFiles) == 0x18, "soundFiles offset");
static_assert(offsetof(BGSStandardSoundDef, soundCharacteristics) == 0x30, "soundCharacteristics offset");
static_assert(offsetof(BGSStandardSoundDef, conditions) == 0x40, "conditions offset");
static_assert(offsetof(BGSStandardSoundDef, unk54) == 0x54, "unk54 offset");

// The random number generator, made on first use. Here the body is taken in; it is also a function of its own at 0x1b53a0.
inline std::uint32_t Function1b53a0(std::uint32_t a_bound)
{
    static Generator_ce4400 generator;
    return generator.Functionce44e0(a_bound);
}
