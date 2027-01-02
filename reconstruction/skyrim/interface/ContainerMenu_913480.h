// Source exposure: mixed (the pinned image listing; community declarations; 2013 symbol map names; through the included headers, CrashLogger names, type information and the Fallout 4, Fallout 3, New Vegas and fo4-private sibling sources named there).
// Code origin: original reconstruction from the pinned image listing, with the declarations of the included merged headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: TESObjectWEAP::IsPlayable follows TESObjectWEAP::Data::IsPlayable of the merged skyrim_shared/actors/Character_68ac70.h
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1403f9830.cpp:174 resembles ExtraDataList::operator new (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// ContainerMenu, ContainerMenu::root, ContainerMenu::itemList, ItemList, ItemList::Item: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); that the function belongs to this menu follows from its neighbours, the item list at 0x48 and the handle of the menu, and is a guess
// ContainerMenu::Function913480, ItemList::Function904df0, a_entry, a_ownerHandle, g_containerHandle3256180: GUESS(low); as in the merged skyrim/interface/InventoryMenu_9457b0.h and ContainerMenu_913020.h
// TESBoundObject, TESObjectWEAP, TESObjectREFR, InventoryEntryData, InventoryEntryData::InventoryEntryData, object, extraLists, countDelta, a_object, a_count, ExtraDataList, ExtraDataList::ExtraDataList: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial views
// kDeleted, kInitiallyDisabled, FORMTYPE: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectWEAP::IsPlayable: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// ExtraDataList::SetHealth: SYMBOLS(tesv-2013-map); as in the merged skyrim_shared/extradata/ContainerItemExtra_156060.h
// ExtraDataList::Function166140, TESObjectREFR::Function2ffba0: GUESS(low); the names of the merged units that compare them
// TESObjectREFR::objectReference, FirstExtraList, IsTakeable, CanBeListed, nonPlayable, kMenuMemoryContext, a_ref, a_size, a_dropper, a_health, takeable, context, entry, unk<offset>: GUESS(low)
// AutoMemContext, BSSimpleList, MemoryManager, NiPointer, ObjectRefHandle, BSHandleRefObject, IMenu, GFxValue, TESForm, FormType: from the included headers, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/AutoMemContext.h"
#include "bscore/BSSimpleList.h"
#include "bscore/MemoryManager.h"
#include "skyrim/ai/BSPointerHandleManagerInterface.h"
#include "skyrim/interface/IMenu_945050.h"
#include "skyrim_shared/forms/TESForm_180a90.h"

// The memory context for what the menus allocate.
constexpr std::uint32_t kMenuMemoryContext = 0x46;

// A kind of item. Partial view.
class TESBoundObject : public TESForm
{
};

// A kind of weapon. Partial view up to the flag of the weapons that the player does not get.
class TESObjectWEAP : public TESBoundObject
{
public:
    static constexpr FormType FORMTYPE = FormType::Weapon;

    // Whether the player may have the weapon.
    bool IsPlayable() const { return ~nonPlayable & 1; }

    std::uint8_t unk20[0x17E];     // 020
    std::uint8_t unk19E : 7;       // 19E
    std::uint8_t nonPlayable : 1;  // 19E
};

// Whether the player may have the object; a weapon keeps the answer in its own data.
inline bool CanBeListed(TESBoundObject* a_object)
{
    return a_object->formType == TESObjectWEAP::FORMTYPE ? static_cast<TESObjectWEAP*>(a_object)->IsPlayable() : a_object->GetPlayable();
}

// What sets one item apart from others of its kind. Partial view: its size and the functions used here.
class ExtraDataList
{
public:
    // Takes the memory from the game's own allocator.
    static void* operator new(std::size_t a_size) { return MemoryManager::Instance().Allocate(a_size, 0, false); }

    ExtraDataList();                                // callee at 0x157420
    void Function166140(TESObjectREFR* a_dropper);  // callee at 0x166140; records who dropped the item
    void SetHealth(float a_health);                 // callee at 0x160630

    std::uint64_t unk00[4];  // 00
};
static_assert(sizeof(ExtraDataList) == 0x20, "ExtraDataList size");

// An object placed in the world. Partial view up to what it is a copy of.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static constexpr std::uint32_t kDeleted = 1u << 5;
    static constexpr std::uint32_t kInitiallyDisabled = 1u << 11;

    float Function2ffba0();  // callee at 0x2ffba0; gives the health of the reference

    std::uint64_t   unk30[2];         // 30
    TESBoundObject* objectReference;  // 40
};
static_assert(offsetof(TESObjectREFR, objectReference) == 0x40, "TESObjectREFR::objectReference offset");

// Whether there is a reference that is neither deleted nor disabled.
inline bool IsTakeable(const TESObjectREFR* a_ref)
{
    return a_ref && (a_ref->formFlags & (TESObjectREFR::kDeleted | TESObjectREFR::kInitiallyDisabled)) == 0;
}

// Some items of one kind with their extra data.
class InventoryEntryData
{
public:
    // Takes the memory from the game's own allocator.
    static void* operator new(std::size_t a_size) { return MemoryManager::Instance().Allocate(a_size, 0, false); }

    InventoryEntryData(TESBoundObject* a_object, std::int32_t a_count);  // callee at 0x227ef0

    // The place of the first stack's extra data, which may be empty.
    ExtraDataList*& FirstExtraList() const { return extraLists->m_item; }

    TESBoundObject*               object;      // 00
    BSSimpleList<ExtraDataList*>* extraLists;  // 08
    std::int32_t                  countDelta;  // 10
};
static_assert(sizeof(InventoryEntryData) == 0x18, "InventoryEntryData size");

// The lines of a menu that shows items. Partial view.
class ItemList
{
public:
    struct Item;

    Item* Function904df0(InventoryEntryData* a_entry, const ObjectRefHandle& a_ownerHandle);  // callee at 0x904df0
};

// Declared again: of the merged headers only ContainerMenu_9129b0.h has the item list in this class, and there the class of the list is only named.
class ContainerMenu : public IMenu
{
public:
    void Function913480(const NiPointer<TESObjectREFR>& a_ref);  // compared: 0x913480

    GFxValue  root;      // 30
    ItemList* itemList;  // 48
};
static_assert(offsetof(ContainerMenu, itemList) == 0x48, "ContainerMenu::itemList offset");

extern ObjectRefHandle g_containerHandle3256180;  // data at 0x3256180
