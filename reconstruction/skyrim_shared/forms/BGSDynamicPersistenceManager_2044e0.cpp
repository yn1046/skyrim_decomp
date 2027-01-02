// Source exposure: mixed (the pinned image listing; community declarations; CrashLogger PDB names; the public Fallout 4 sibling decompilation; through merged units, the sibling fo4-private, the siblings and symbol names that bscore/BSTScatterTable.h names and the sibling f3_decomp).
// Code origin: original reconstruction from the pinned image listing, except the bodies listed under Adapted bodies; names as labelled in the header
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2.json
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_14018b9d0.cpp:288 (the same function of Fallout 4; read after this one was written, its names were taken; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_14018b9d0.cpp:274 (BGSSaveLoadGame::IsLoading; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_14018cbb0.cpp:238 (ConstructUnloadedRef, through the merged skyrim_shared/refs/FreeFunction_205ff0.cpp; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_00560000_o2.cpp:17478 resembles BGSSaveLoadGame::IsLoading (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332 (BSTArray::Add, through the merged bscore/BSTArray_ce0a20.h, the only file used for it)
// 0x2044e0 BGSDynamicPersistenceManager::PromoteReferences
// CI hash: 0x2044e0 ?PromoteReferences@BGSDynamicPersistenceManager@@QEAAXAEBV?$BSTArray@UUnloadedRefData@@@@PEAVTESForm@@AEAV?$BSTArray@V?$BSPointerHandle@VTESObjectREFR@@@@@@@Z
// Adapted bodies: ConstructUnloadedRef from momusdigital/f4_decomp@ac7151ed src/f4global/f4g_14018cbb0.cpp:238 (CC0-1.0), copied from the merged skyrim_shared/refs/FreeFunction_205ff0.cpp; ScatterTable_205d10::~ScatterTable_205d10 from this repository, copied from the merged unmapped/support/ScatterTable_205d10.cpp; AddUnchecked after BSTArray::AddUnchecked in the merged bscore/BSTArray_ce0a20.h, which has it from fo4-private@1b765c70 src/BSCore/BSTArray.h:332 (author-permission); BGSSaveLoadGame::IsLoading from momusdigital/f4_decomp@ac7151ed (CC0-1.0), as in skyrim_shared/saveload/BGSSaveLoadGame_618000.h.
// Adapted bodies, run from the included headers: BSTArray::size, capacity and data and the BSScrapArray destructor (bscore/BSScrapArray.h); AutoMemContext::AutoMemContext (bscore/AutoMemContext.h); NiPointer and the table members are credited in their own headers. The handle lookup runs through the merged skyrim_shared/refs/BSPointerHandleLookup.h, whose own lines credit it.
// The adapted bodies and the names that came with them: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// AddUnchecked follows a body that came through a merged unit: SIBLING(fo4-private@1b765c70, author-permission)
// ReserveMore, a_array, a_count: GUESS(low); the step of BSScrapArray::ReserveMore in bscore/BSScrapArray.h, for a heap array
#include "BGSDynamicPersistenceManager_2044e0.h"

// Appends a copy of an item to a heap or scrap array; like BSTArray::AddUnchecked it does not look whether there was memory.
template <class Allocator, class Array, class T>
static inline void AddUnchecked(Array& a_array, const T& a_item)
{
    const std::uint32_t index = a_array.AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(&a_array), a_array.capacity(), sizeof(T));
    new (&a_array.data()[index]) T(a_item);
}

// Makes room for a number of items beyond those that an array holds.
template <class Array>
static inline void ReserveMore(Array& a_array, std::uint32_t a_count)
{
    if (a_count + a_array.size() > a_array.capacity()) {
        a_array.Reserve(a_count + a_array.size());
    }
}

// Promotes the references of a list for an owner and collects the handles of those that were taken. References that are not
// loaded are noted first, each number once, and made afterwards.
void BGSDynamicPersistenceManager::PromoteReferences(const BSTArray<UnloadedRefData>& a_refDataArray, TESForm* a_owner, BSTArray<ObjectRefHandle>& a_promotedReferences)
{
    constexpr std::uint32_t kPersistenceContext = 103;

    AutoMemContext context(kPersistenceContext);
    a_promotedReferences.clear(false);

    BSScrapArray<const UnloadedRefData*> unloadedRefs;
    ReserveMore(a_promotedReferences, a_refDataArray.size());

    RefIDMap refIDsToLoad;
    for (std::uint32_t i = 0; i < a_refDataArray.size(); ++i) {
        const UnloadedRefData& data = a_refDataArray.data()[i];
        TESForm* const form = LookupFormByID205ff0(data.iRefID);
        if (form) {
            const NiPointer<TESObjectREFR> ref(const_cast<TESObjectREFR*>(form->AsReference2()));
            if (ref && PromoteReference(ref.get(), a_owner)) {
                AddUnchecked<BSTArrayHeapAllocator>(a_promotedReferences, ref->CreateRefHandle());
            }
        } else if (!refIDsToLoad.table.Contains(data.iRefID)) {
            NoOpPreviousValueFunctor previousValue;
            refIDsToLoad.table.SetAtImpl(data.iRefID, true, previousValue);
            AddUnchecked<BSScrapArrayAllocator>(unloadedRefs, &data);
        }
    }

    g_promotingReferences_tls_0x5dc = true;
    NiPointer<TESObjectREFR> ref;
    for (std::uint32_t i = 0; i < unloadedRefs.size(); ++i) {
        ConstructUnloadedRef(*unloadedRefs[i], ref);
        if (ref && PromoteReference(ref.get(), a_owner)) {
            AddUnchecked<BSTArrayHeapAllocator>(a_promotedReferences, ref->CreateRefHandle());
        }
    }
    g_promotingReferences_tls_0x5dc = false;

    if (!g_saveLoadGame3223e18->IsLoading()) {
        g_saveLoadGame3223e18->Function615af0(false);
    }
}
