// Source exposure: mixed (the pinned image listing; community declarations; CrashLogger PDB names; the public Fallout 4 sibling decompilation; through merged units, the sibling fo4-private, the siblings and symbol names that bscore/BSTScatterTable.h names and the sibling f3_decomp).
// Code origin: original reconstruction from the pinned image listing, except the bodies listed under Adapted bodies; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_14018b9d0.cpp:288 (the same function of Fallout 4; read after this one was written, its names were taken; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_14018b9d0.cpp:274 (BGSSaveLoadGame::IsLoading; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_14018cbb0.cpp:238 (ConstructUnloadedRef, through the merged skyrim_shared/refs/FreeFunction_205ff0.cpp; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_00560000_o2.cpp:17478 resembles BGSSaveLoadGame::IsLoading (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332 (BSTArray::Add, through the merged bscore/BSTArray_ce0a20.h, the only file used for it)
// Adapted bodies: ConstructUnloadedRef from momusdigital/f4_decomp@ac7151ed src/f4global/f4g_14018cbb0.cpp:238 (CC0-1.0), copied from the merged skyrim_shared/refs/FreeFunction_205ff0.cpp; ScatterTable_205d10::~ScatterTable_205d10 from this repository, copied from the merged unmapped/support/ScatterTable_205d10.cpp; AddUnchecked after BSTArray::AddUnchecked in the merged bscore/BSTArray_ce0a20.h, which has it from fo4-private@1b765c70 src/BSCore/BSTArray.h:332 (author-permission); BGSSaveLoadGame::IsLoading from momusdigital/f4_decomp@ac7151ed (CC0-1.0), as in skyrim_shared/saveload/BGSSaveLoadGame_618000.h.
// Adapted bodies, run from the included headers: BSTArray::size, capacity and data and the BSScrapArray destructor (bscore/BSScrapArray.h); AutoMemContext::AutoMemContext (bscore/AutoMemContext.h); NiPointer and the table members are credited in their own headers. The handle lookup runs through the merged skyrim_shared/refs/BSPointerHandleLookup.h, whose own lines credit it.
// BGSDynamicPersistenceManager, BGSDynamicPersistenceManager::PromoteReference: CRASHLOGGER_PDB(59818@2026.10.24)
// BGSDynamicPersistenceManager::PromoteReferences, IsLoading: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// AddUninitialized: SIBLING(fo4-private@1b765c70, author-permission); declared in the included array header
// BGSSaveLoadGame: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); a partial view, because skyrim_shared/saveload/BGSSaveLoadGame_618000.h brings another BSTArrayHeapAllocator than bscore/BSScrapArray.h
// ObjectRefHandle: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BGSSaveLoadGame::Function615af0, BGSSaveLoadGame::kLoadingBit, a_flag, unk000, g_saveLoadGame3223e18: GUESS(low)
// BGSSaveLoadGame::globalFlags: CRASHLOGGER_PDB(59818@2026.10.24)
// RefIDMap, RefIDMap::unk00, RefIDMap::table, AddUnchecked, kPersistenceContext, g_promotingReferences_tls_0x5dc: GUESS(low)
// a_ref, a_owner, a_refDataArray, a_promotedReferences, context, unloadedRefs, refIDsToLoad, previousValue, a_array, a_item: GUESS(low)
// The class is declared again here: skyrim_shared/forms/BGSDynamicPersistenceManager_2049c0.h has its own partial TESForm and array classes, which cannot stand beside those of the lookup.
#pragma once

#include <cstddef>
#include <cstdint>
#include <new>

#include "../refs/FreeFunction_205ff0.h"
#include "../../bscore/AutoMemContext.h"
#include "../../bscore/BSScrapArray.h"
#include "../../unmapped/support/ScatterTable_205d10.h"

// Partial view: what the function below uses.
class BGSSaveLoadGame
{
public:
    void Function615af0(bool a_flag);  // callee at 0x615af0

    bool IsLoading() const { return ((globalFlags >> kLoadingBit) & 1) != 0; }

    // The bit of globalFlags that is set while a game is loaded.
    static constexpr std::uint32_t kLoadingBit = 1;

    std::uint8_t  unk000[0x340];  // 000
    std::uint32_t globalFlags;    // 340
};
static_assert(offsetof(BGSSaveLoadGame, globalFlags) == 0x340, "BGSSaveLoadGame::globalFlags offset");

extern BGSSaveLoadGame* g_saveLoadGame3223e18;  // data at 0x3223e18

// A number that stands for a reference.
using ObjectRefHandle = BSPointerHandle<TESObjectREFR>;

// Keeps references that scripts and quests hold in memory for as long as they are needed.
class BGSDynamicPersistenceManager
{
public:
    bool PromoteReference(TESObjectREFR* a_ref, TESForm* a_owner);  // callee at 0x2049c0
    void PromoteReferences(const BSTArray<UnloadedRefData>& a_refDataArray, TESForm* a_owner, BSTArray<ObjectRefHandle>& a_promotedReferences);  // compared: 0x2044e0
};

// The numbers of the references that are still to be made. The table stands behind a word that nothing here reads.
class RefIDMap
{
public:
    std::uint64_t       unk00;  // 00
    ScatterTable_205d10 table;  // 08
};
static_assert(offsetof(RefIDMap, table) == 0x08, "RefIDMap::table offset");

// Set while references are made here; purpose guessed.
extern __declspec(thread) bool g_promotingReferences_tls_0x5dc;

// Destroys every used entry, then gives the slots back to the scrap heap and resets the counts.
// noinline: own body at 0x205d10, compared by the merged unit unmapped/support/ScatterTable_205d10.cpp; the image calls it out of line
__declspec(noinline) inline ScatterTable_205d10::~ScatterTable_205d10()
{
    EntryType* const pOldTable = kStorage.pTable;

    // Destroy the entries in use.
    if (pOldTable) {
        EntryType* pEntry = kStorage.pTable;
        std::uint32_t uiCount = uiSize;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                DestroyValue_206290(pEntry, &pEntry->Value);
                pEntry->pNext = nullptr;
            }
            ++pEntry;
        }
    }

    // Free the slots.
    if (pOldTable) {
        kStorage.pHeap->Deallocate(kStorage.pTable);
        uiSize = 0;
        uiFree = 0;
        kStorage.pTable = nullptr;
        uiLastFree = 0;
    } else {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
}

// A reference to a disabled actor also loses its process again.
// noinline: own body at 0x205ff0, compared by the merged unit skyrim_shared/refs/FreeFunction_205ff0.cpp; the image calls it out of line
__declspec(noinline) inline void ConstructUnloadedRef(const UnloadedRefData& a_data, NiPointer<TESObjectREFR>& a_outRef)
{
    constexpr std::uint32_t kCacheSize = 0x4000;
    constexpr int           kCell = 0x3C;        // form types
    constexpr int           kWorldSpace = 0x47;
    constexpr int           kActor = 0x3E;
    constexpr std::uint32_t kInitiallyDisabled = 0x800;

    a_outRef = nullptr;
    g_cell21a3670 = nullptr;
    g_worldSpace21a3678 = nullptr;
    File205ff0*    foundFile = nullptr;
    TESForm* const parentSpace = LookupFormByID205ff0(a_data.iParentSpaceID);
    if (parentSpace) {
        const TESFileArray* const files = parentSpace->sourceFiles.array;
        std::int32_t              index = (files ? files->size : 0) - 1;
        for (; index >= 0 && !foundFile; --index) {
            File205ff0* const file = GetFormFile205ff0(parentSpace, index)->Duplicate(kCacheSize);
            const int         formType = static_cast<int>(parentSpace->formType);
            switch (formType) {
            case kCell: {
                Cell205ff0* const   cell = static_cast<Cell205ff0*>(parentSpace);
                const std::uint32_t offset = cell->GetTempDataOffset(file);
                bool                found;
                if (offset) {
                    found = file->Seek(offset);
                } else {
                    found = file->SeekForm(cell);
                }
                if (found && Cell205ff0::FindReferenceInFile(file, a_data.iRefID)) {
                    g_cell21a3670 = cell;
                    foundFile = file;
                }
                break;
            }
            case kWorldSpace: {
                WorldSpace205ff0* const worldSpace = static_cast<WorldSpace205ff0*>(parentSpace);
                const std::uint32_t     cellKey = a_data.uiCellKey;
                if (worldSpace->SeekCell(file, static_cast<std::int16_t>(cellKey >> 16), static_cast<std::int16_t>(cellKey)) &&
                    Cell205ff0::FindReferenceInFile(file, a_data.iRefID)) {
                    g_worldSpace21a3678 = worldSpace;
                    foundFile = file;
                }
                break;
            }
            }
        }
    }
    gFlags_tls_0x670 |= 1;
    g_suppressCellCreation_tls_0x5d8 = true;
    if (foundFile && g_dataHandler219ded8->ConstructObject(foundFile, false, nullptr, true)) {
        TESForm* const form = LookupFormByID205ff0(a_data.iRefID);
        a_outRef = form ? const_cast<TESObjectREFR*>(form->AsReference2()) : nullptr;
    }
    if (a_outRef) {
        a_outRef->InitItemImpl();
        TESForm* const     ref = a_outRef.get();
        Actor205ff0* const actor = static_cast<int>(ref->formType) == kActor ? static_cast<Actor205ff0*>(ref) : nullptr;
        if (actor) {
            const bool disabled = (actor->formFlags & kInitiallyDisabled) != 0;
            if (disabled) {
                ProcessLists* const processLists = g_processLists219e570;
                processLists->RemoveReference(actor->GetActorHandle(), actor->GetCurrentProcessType());
                delete actor->currentProcess;
                actor->currentProcess = nullptr;
            }
        }
    }
    gFlags_tls_0x670 &= ~1u;
    g_suppressCellCreation_tls_0x5d8 = false;
    g_cell21a3670 = nullptr;
    g_worldSpace21a3678 = nullptr;
}
