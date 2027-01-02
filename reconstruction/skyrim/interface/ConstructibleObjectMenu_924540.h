// Source exposure: mixed (community declarations; CrashLogger PDB names; 2013 map names; sibling sources f4_decomp and fo4-private through the merged headers; the executable's run-time type information; the pinned image listing).
// Code origin: written from the pinned image listing; the class layouts are declarations from CommonLibSSE-NG; the helpers named below are adapted from merged headers
// Adapted bodies: BGSKeywordForm::ForEachKeyword, through skyrim_shared/forms/TESBoundObject_2ffd70.h, and the steps of CategoryMap::Find, through bscore/BSTHashMap_3d5c70.h, from momusdigital/f4_decomp@ac7151ed (CC0-1.0); BSTArrayWithPositions::AddFromArgument after BSTArray::Add, from fo4-private@1b765c70 (author-permission), through bscore/BSTArray_ce0a20.h; files and lines below
// Adapted bodies: BSTArrayPosition::operator!= and the two ends of BSTArrayWithPositions, from skyrim/interface/CraftingSubMenu_918c30.h (MIT); GFxValue::GFxValue, ReleaseManagedValue, IsObject, GetMember and Invoke, from CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/G/GFxValue.cpp:476, :1008, :692, :818 and :829 (MIT), through skyrim/interface/GFxValue_918c30.h
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1409d0000_a_o2.cpp:884
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1402d0000_3_f2.cpp:69
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1405d0000_d_o2.cpp:939
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: LicenseRef-Author-Permission
// The adapted bodies of ForEachKeyword and Find: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// The adapted body of AddFromArgument: SIBLING(fo4-private@1b765c70, author-permission)
// CraftingSubMenus::CraftingSubMenu, CraftingSubMenus::ConstructibleObjectMenu: EXE_RTTI STANDIN; declared again because the merged headers of the menu have neither typed entries nor a form class with its virtual functions
// CraftingSubMenu::Unk_02, CraftingSubMenu::Unk_03, HasItemPreview, ProcessUserEvent, CraftingSubMenu::Unk_06, SetItemCardInfo, a_control, a_itemCard: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// view, furniture, itemCard, CraftingSubMenu::unk030, craftingMenu, itemList, entryList: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// ItemCard, TESFurniture, BSFixedString: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); forward-declared only
// TESFurnitureEvent: EXE_RTTI
// ItemEntry, ItemEntry::constructibleObject, ItemEntry::filterFlag: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// PopulateEntryList, ConstructibleObjectMenu::Function9180d0, ConstructibleObjectMenu::Function918c30, ConstructibleObjectMenu::Function9283d0, ConstructibleObjectMenu::entries, ConstructibleObjectMenu::categories: GUESS(low)
// MagicItem: EXE_RTTI STANDIN; partial view, as in skyrim/magic/ActorMagicCaster_5bfdd0.h
// IsFood: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BGSConstructibleObject, TESDataHandler, createdItem, TESDataHandler::formArrays: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); as in skyrim/interface/CraftingSubMenu_918c30.h, whose form class lacks the virtual functions
// BGSConstructibleObject::CanBeCreatedOnWorkbench, a_bench, a_checkConditions: SIBLING(fo4-private@1b765c70, author-permission); the name of the merged skyrim_shared/forms/BGSConstructibleObject_25e3b0.h
// CRC32Calculator: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN
// SizeOf32: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Entry::next: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// CategoryMap: GUESS(low) STANDIN; the name of the merged skyrim/interface/ConstructibleObjectMenu_9194a0.h, whose table has no lookup; the image copies it with the constructor that bscore/BSTHashMap_8919f0.h compares
// Begin, End: SYMBOLS(tesv-2013-map); as in the merged skyrim/interface/CraftingSubMenu_918c30.h
// CategoryMap::Entry, CategoryMap::Table, CategoryMap::Find, CategoryMap::unk00, table, Entry::key, Entry::value, Table::unk00, capacity, freeCount, lastFree, sentinel, Table::unk18, Table::entries: GUESS(low)
// BSTArrayPosition, BSTArrayWithPositions, AddFromArgument, Sort, GetCreatedItem, Function917370, Function91fa20: GUESS(low)
// kAlchemyItemFormType, kConstructibleObjectFormType, kFormTypeCount, kFoodFilter, kOtherFilter, kLastFilterBit: GUESS(low); the two form types have the values of the community list
// g_dataHandler219ded8, g_string196f638, g_string1973b00: GUESS(low); the names of merged units
// MagicItem::Unk53, MagicItem::Unk54, MagicItem::Unk55, MagicItem::Unk56, MagicItem::Unk57, MagicItem::Unk58, MagicItem::Unk59, MagicItem::Unk5A, MagicItem::Unk5B, MagicItem::Unk5C, unk000, unk080, unk20, unk48, a_argument, a_compare, a_crc, a_data, a_entries, a_first, a_flag, a_item, a_key, a_last, a_left, a_object, a_other, a_right, a_value: GUESS(low)
// BSTArray, BSTArrayIterator, BSTArrayHeapAllocator, BSTEventSink, TESForm, TESBoundObject, BGSKeywordForm, BGSKeyword, FormType, GFxValue, FxDelegateHandler, GFxMovieView: from the included headers, labelled there
#pragma once

#include <cstddef>
#include <cstdint>
#include <new>

#include "../../bscore/BSTArray_ce0a20.h"
#include "../../bscore/BSTEventSink.h"
#include "../../skyrim_shared/forms/TESBoundObject_2ffd70.h"
#include "GFxValue_918c30.h"
#include "IMenu.h"

class BSFixedString;
class ItemCard;
class TESFurniture;
struct TESFurnitureEvent;

extern const char g_string196f638[];  // external: 0x196f638
extern const char g_string1973b00[];  // external: 0x1973b00

// The form types of potions and food and of recipes, which the merged list of form types leaves out.
constexpr FormType kAlchemyItemFormType = static_cast<FormType>(0x2E);
constexpr FormType kConstructibleObjectFormType = static_cast<FormType>(0x31);
// The number of form types that the data handler lists.
constexpr std::size_t kFormTypeCount = 0x8A;

// A spell, potion or other form with magic effects. Partial view: the slots up to the one that is called.
class MagicItem : public TESBoundObject
{
public:
    virtual void Unk53();         // 53
    virtual void Unk54();         // 54
    virtual void Unk55();         // 55
    virtual void Unk56();         // 56
    virtual void Unk57();         // 57
    virtual void Unk58();         // 58
    virtual void Unk59();         // 59
    virtual void Unk5A();         // 5A
    virtual void Unk5B();         // 5B
    virtual void Unk5C();         // 5C
    virtual bool IsFood() const;  // 5D
};

// A recipe; only the created item is named.
class BGSConstructibleObject : public TESForm
{
public:
    // The item that the recipe makes.
    TESForm* GetCreatedItem() const { return createdItem; }
    bool     CanBeCreatedOnWorkbench(TESFurniture* a_bench, bool a_checkConditions) const;  // callee at 0x25e3b0

    std::uint8_t unk20[0x20];  // 20
    TESForm*     createdItem;  // 40
    std::uint8_t unk48[0x10];  // 48
};
static_assert(offsetof(BGSConstructibleObject, createdItem) == 0x40, "BGSConstructibleObject::createdItem offset");
static_assert(sizeof(BGSConstructibleObject) == 0x58, "BGSConstructibleObject size");

// A place in an engine array that is compared with another one by value, as in skyrim_shared/world/TESObjectCELL_2ba8b0.h;
// the iterator of the included array header takes the other one by reference.
template <class T>
class BSTArrayPosition : public BSTArrayIterator<T>
{
public:
    // Starts at an element, or at nothing.
    explicit BSTArrayPosition(T* a_item) : BSTArrayIterator<T>(a_item) {}

    // Whether two places differ.
    bool operator!=(BSTArrayPosition a_other) const { return this->pItem != a_other.pItem; }
};

template <class T>
class BSTArrayWithPositions;

// Orders the elements from a_first to a_last.
template <class T>
void Function917370(BSTArrayWithPositions<T>& a_entries, std::int32_t (*a_compare)(const T&, const T&), std::uint32_t a_first, std::uint32_t a_last);  // callee at 0x917370

// An engine array on the heap with the steps that the crafting menus use.
template <class T>
class BSTArrayWithPositions : public BSTArray<T, BSTArrayHeapAllocator>
{
public:
    // Appends an element built from the argument; an array that cannot grow stays as it is.
    template <class A>
    void AddFromArgument(const A& a_argument)
    {
        const std::uint32_t index = this->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), this->QAllocSize(), sizeof(T));
        if (index != BSTArrayBase::kNoIndex) {
            new (this->QItems() + index) T(a_argument);
        }
    }

    // Orders the elements.
    void Sort(std::int32_t (*a_compare)(const T&, const T&))
    {
        if (this->QSize() > 1) {
            Function917370(*this, a_compare, 0, this->QSize() - 1);
        }
    }

    // The first element, or nothing when the array is empty.
    BSTArrayPosition<T> Begin() { return BSTArrayPosition<T>(this->QSize() == 0 ? nullptr : this->QItems()); }
    // The place after the last element, or nothing when the array is empty.
    BSTArrayPosition<T> End() { return BSTArrayPosition<T>(this->QSize() == 0 ? nullptr : this->QItems() + this->QSize()); }
};

// The loaded game data: one array of forms for every form type.
class TESDataHandler
{
public:
    std::uint8_t                    unk000[0x10];                // 000
    BSTArrayWithPositions<TESForm*> formArrays[kFormTypeCount];  // 010
};
static_assert(sizeof(TESDataHandler) == 0x10 + kFormTypeCount * 0x18, "TESDataHandler partial size");

extern TESDataHandler* g_dataHandler219ded8;  // external: 0x219ded8

// The engine's checksum functions. Each stores the checksum of the data in a_crc.
class CRC32Calculator
{
public:
    static void SizeOf32(std::uint32_t& a_crc, std::uint32_t a_data);  // callee at 0xce2570
};

// Keeps the category of each keyword, keyed by the keyword's form number.
class CategoryMap
{
public:
    // One place of the table; it is free while next is null.
    struct Entry
    {
        std::uint32_t key;    // 00
        std::uint32_t value;  // 04
        Entry*        next;   // 08
    };

    // The places, chained where several keys fall on one.
    class Table
    {
    public:
        ~Table();  // callee at 0x293b10

        std::uint32_t unk00;      // 00
        std::uint32_t capacity;   // 04
        std::uint32_t freeCount;  // 08
        std::uint32_t lastFree;   // 0C
        const Entry*  sentinel;   // 10
        std::uint64_t unk18;      // 18
        Entry*        entries;    // 20
    };

    CategoryMap(const CategoryMap& a_other);  // callee at 0x918f50

    // Looks a key up; hands its value out when it is there.
    bool Find(std::uint32_t a_key, std::uint32_t& a_value) const
    {
        std::uint32_t hash;
        CRC32Calculator::SizeOf32(hash, a_key);
        if (table.entries) {
            const Entry* entry = &table.entries[hash & (table.capacity - 1)];
            if (entry->next) {
                do {
                    if (entry->key != a_key) {
                        entry = entry->next;
                    } else {
                        a_value = entry->value;
                        return true;
                    }
                } while (entry != table.sentinel);
            }
        }
        return false;
    }

    std::uint64_t unk00;  // 00
    Table         table;  // 08
};
static_assert(sizeof(CategoryMap) == 0x30, "CategoryMap size");

namespace CraftingSubMenus
{
    // The part that the menus of all crafting stations share.
    class CraftingSubMenu : public FxDelegateHandler, public BSTEventSink<TESFurnitureEvent>
    {
    public:
        ~CraftingSubMenu() override;                              // 00
        virtual void Unk_02();                                    // 02
        virtual void Unk_03();                                    // 03
        virtual bool HasItemPreview();                            // 04
        virtual bool ProcessUserEvent(BSFixedString* a_control);  // 05
        virtual void Unk_06();                                    // 06
        virtual void SetItemCardInfo(ItemCard* a_itemCard);       // 07

        GFxMovieView* view;          // 018
        TESFurniture* furniture;     // 020
        ItemCard*     itemCard;      // 028
        GFxValue*     unk030;        // 030
        GFxValue      craftingMenu;  // 038
        GFxValue      itemList;      // 050
        GFxValue      entryList;     // 068
        std::uint8_t  unk080[0x80];  // 080
    };
    static_assert(offsetof(CraftingSubMenu, furniture) == 0x20, "CraftingSubMenu::furniture offset");
    static_assert(offsetof(CraftingSubMenu, craftingMenu) == 0x38, "CraftingSubMenu::craftingMenu offset");
    static_assert(sizeof(CraftingSubMenu) == 0x100, "CraftingSubMenu size");

    // The menu of the forge and the other stations that make items.
    class ConstructibleObjectMenu : public CraftingSubMenu
    {
    public:
        // One recipe of the list.
        struct ItemEntry
        {
            // Starts without a filter.
            explicit ItemEntry(BGSConstructibleObject* a_object) : constructibleObject(a_object), filterFlag(0) {}

            BGSConstructibleObject* constructibleObject;  // 00
            std::uint32_t           filterFlag;           // 08
        };
        static_assert(sizeof(ItemEntry) == 0x10, "ItemEntry size");

        // guess: the filters of food and of recipes whose item has no category; the other bits stand for the categories
        static constexpr std::uint32_t kFoodFilter = 0x20000;
        static constexpr std::uint32_t kOtherFilter = 0x40000000;
        // The last category that a filter has a bit for.
        static constexpr std::uint32_t kLastFilterBit = 31;

        void PopulateEntryList();                                                       // compared: 0x924540
        void Function9180d0(BSTArrayWithPositions<ItemEntry>& a_entries);               // callee at 0x9180d0
        void Function918c30(BSTArrayWithPositions<ItemEntry>& a_entries, bool a_flag);  // callee at 0x918c30
        void Function9283d0();                                                          // callee at 0x9283d0

        BSTArrayWithPositions<ItemEntry> entries;     // 100
        CategoryMap                      categories;  // 118
    };
    static_assert(offsetof(ConstructibleObjectMenu, entries) == 0x100, "ConstructibleObjectMenu::entries offset");
    static_assert(offsetof(ConstructibleObjectMenu, categories) == 0x118, "ConstructibleObjectMenu::categories offset");
}

// Compares two recipes for the order of the list.
std::int32_t Function91fa20(const CraftingSubMenus::ConstructibleObjectMenu::ItemEntry& a_left, const CraftingSubMenus::ConstructibleObjectMenu::ItemEntry& a_right);  // callee at 0x91fa20
