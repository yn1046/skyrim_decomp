// Source exposure: mixed (the executable's run-time type information; the pinned image listing; the public Fallout: New Vegas sibling decompilation; names of the public Fallout 4 sibling decompilation through merged headers; the public Fallout 3 and the anonymous Fallout 4 sibling through the included headers; CrashLogger PDB names and community declarations through the included shared headers).
// Code origin: first reconstructed from the pinned image listing, then named and adapted after the cited sibling body; names as labelled in the header
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: LicenseRef-Author-Permission
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout/ai/sandboxpackage.cpp:263 (SandBoxActorPackageData::InitLoadGame, CC0-1.0)
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:447 (BSTArray::DestructItems, through bscore/BSTArray_ce0a20.h)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsmenu/debugtext_ob1_variant.cpp:1535 (NiPointer::~NiPointer, through gamebryo/nimain/NiPointer.h; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp:2513 (NiPointer::~NiPointer, through gamebryo/nimain/NiPointer.h; CC0-1.0)
// The body of BSTArray::DestructItems: SIBLING(fo4-private@1b765c70, author-permission)
// The body of NiPointer::~NiPointer: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// The body of NiPointer::~NiPointer: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2.json
// 0x7bf9e0 SandBoxActorPackageData::InitLoadGame
// CI hash: 0x7bf9e0 ?InitLoadGame@SandBoxActorPackageData@@UEAAXPEAVActorPackageLoadFormBuffer@@@Z
// Adapted bodies: SandBoxActorPackageData::InitLoadGame, from the cited sibling. From the included headers, credited there: BSTArray::DestructItems (bscore/BSTArray_ce0a20.h), NiPointer::~NiPointer (gamebryo/nimain/NiPointer.h)
#include "SandBoxActorPackageData_7bf9e0.h"

// Whether an entry for this procedure is of use only with a target.
inline bool NeedsTarget(SANDBOX_PROCEDURE a_procedure)
{
    switch (a_procedure) {
    case SANDBOX_PROCEDURE::kEat:
    case SANDBOX_PROCEDURE::kUnk04:
        return false;
    }
    return true;
}

// Sets the references up again after loading: marks those of handle4C and handle54, drops the entries that lost the
// target they need, reserves the marker on the reference of handle4C or starts over without it, and, when that was not
// done yet, reads the idle time from the patrol data of the reference of handle14, if that one has a linked reference.
void SandBoxActorPackageData::InitLoadGame(ActorPackageLoadFormBuffer*)
{
    constexpr std::int32_t  kNoProcedure = -1;
    constexpr std::uint8_t  kNoMarker = 0x7F;
    constexpr std::uint32_t kNever = 0xFFFFFFFF;
    constexpr float         kMillisecondsPerSecond = 1000.0f;

    ObjectRefPtr current(handle4C);
    if (current) {
        current->Function2e4920(true);
    }
    ObjectRefPtr previous(handle54);
    if (previous) {
        previous->Function2e4920(true);
    }

    std::int32_t count = potentialTargets.QSize();
    bool         startOver = false;
    for (std::int32_t i = 0; i < count;) {
        const SandBoxEntry& entry = ReadAt(potentialTargets, i);
        if (!entry.target && NeedsTarget(entry.procedure)) {
            RemoveUnordered(potentialTargets, i, 1);
            --count;
            startOver = true;
        } else {
            ++i;
        }
    }

    if (current) {
        if (current->Function2ff6d0(false)) {
            current->SetMarkerReserved(unk50, nullptr, true, false);
        } else {
            startOver = true;
        }
    }
    if (startOver || !current) {
        unk0C = kNoProcedure;
        unk10 = 0;
        handle4C = ObjectRefHandle();
        unk50 = kNoMarker;
        unk44 = 1;
        unk40 = 0;
    }

    ObjectRefPtr place(handle14);
    if (place && unk20 == 0) {
        unk20 = kNever;
        if (place->extraList.GetLinkedRef(nullptr)) {
            unk20 = 0;
            const PatrolRefData* patrol = place->extraList.Function16d980();
            if (patrol) {
                unk20 = static_cast<std::uint32_t>(patrol->idleTime * kMillisecondsPerSecond) + g_counterValue3275610;
            }
        }
    }
}
