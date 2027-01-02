// Near miss: 14.0 alignment distance | register-schedule
// Source exposure: mixed (the pinned image listing; community headers).
// Code origin: original reconstruction from the pinned image listing; the layouts follow the community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x928d50 EnchantConstructMenu::Function928d50
// Adapted bodies: none
// EnchantConstructMenu, CategoryListEntry, EnchantmentEntry, ItemChangeEntry, FilterFlag, filterFlag, selected, enabled, data, listEntries, item, soulGem, effects, TESBoundObject, TESObjectARMO, EnchantmentItem, wornRestrictions, InventoryEntryData, BGSListForm, BGSKeywordForm, formType, object, Setting: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial views
// KeywordSearch, ForEachKeyword, HasKeywordOf, ShowNotification991a30, g_setting20affb0, EntryPointer, EntryArray, GoesWithSelection, Refuse, a_index, a_notify, allowed, entry, armor, fits: GUESS(low)
#include <cstddef>
#include <cstdint>

enum class FormType : std::uint8_t
{
    Armor = 0x1A
};

struct BGSListForm;

struct TESBoundObject
{
    std::uint8_t unk00[0x1A];  // 00
    FormType     formType;     // 1A
    std::uint8_t unk1B[0x15];  // 1B
};

// Looks for one of the keywords of a list.
struct KeywordSearch
{
    explicit KeywordSearch(const BGSListForm* a_list) : list(a_list), found(false) {}

    const BGSListForm* list;   // 00
    bool               found;  // 08
};

struct BGSKeywordForm
{
    void ForEachKeyword(KeywordSearch& a_search) const;

    bool HasKeywordOf(const BGSListForm* a_list) const
    {
        KeywordSearch search(a_list);
        if (a_list) {
            ForEachKeyword(search);
        }
        return search.found;
    }

    void* unk00[3];  // 00
};

struct TESObjectARMO : TESBoundObject
{
    std::uint8_t   unk30[0x1A8];  // 030
    BGSKeywordForm keywords;      // 1D8
};
static_assert(offsetof(TESObjectARMO, keywords) == 0x1D8, "TESObjectARMO::keywords offset");

struct EnchantmentItem
{
    std::uint8_t unk00[0xB8];       // 00
    BGSListForm* wornRestrictions;  // B8
};

struct InventoryEntryData
{
    TESBoundObject* object;  // 00
};

enum class FilterFlag : std::uint32_t
{
    EnchantWeapon = 0x1,
    EnchantArmor = 0x4,
    EffectWeapon = 0x10,
    EffectArmor = 0x20
};

struct CategoryListEntry
{
    void*         vtable;      // 00
    std::uint32_t refCount;    // 08
    FilterFlag    filterFlag;  // 0C
    bool          selected;    // 10
    bool          enabled;     // 11
};

struct ItemChangeEntry : CategoryListEntry
{
    InventoryEntryData* data;  // 18
};

struct EnchantmentEntry : CategoryListEntry
{
    EnchantmentItem* data;  // 18
};
static_assert(offsetof(EnchantmentEntry, data) == 0x18, "EnchantmentEntry::data offset");

template <class T>
struct EntryPointer
{
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    explicit operator bool() const { return ptr != nullptr; }

    T* ptr;  // 00
};

template <class T>
struct EntryArray
{
    std::uint32_t QSize() const { return size; }
    T& operator[](std::uint32_t a_index) { return items[a_index]; }

    T*            items;     // 00
    std::uint32_t capacity;  // 08
    std::uint32_t unk0C;     // 0C
    std::uint32_t size;      // 10
    std::uint32_t unk14;     // 14
};

struct Setting
{
    void*       vtable;  // 00
    const char* text;    // 08
    const char* name;    // 10
};

extern Setting g_setting20affb0;  // the message that an item cannot carry an enchantment

void ShowNotification991a30(const char* a_text, const char* a_sound, bool a_cancel);

class EnchantConstructMenu
{
public:
    bool Function928d50(std::uint32_t a_index, bool a_notify);
    bool GoesWithSelection(CategoryListEntry* a_entry);

    std::uint8_t                                unk000[0x118];  // 000
    EntryArray<EntryPointer<CategoryListEntry>> listEntries;    // 118
    std::uint8_t                                unk130[0x40];   // 130
    EntryPointer<ItemChangeEntry>               item;           // 170
    EntryPointer<ItemChangeEntry>               soulGem;        // 178
    EntryArray<EntryPointer<EnchantmentEntry>>  effects;        // 180
};
static_assert(offsetof(EnchantConstructMenu, item) == 0x170, "EnchantConstructMenu::item offset");
static_assert(offsetof(EnchantConstructMenu, effects) == 0x180, "EnchantConstructMenu::effects offset");

inline bool Refuse(bool a_notify)
{
    if (a_notify) {
        ShowNotification991a30(g_setting20affb0.text, nullptr, true);
    }
    return false;
}

// Whether an entry is of the kind, weapon or armor, of what is selected already.
inline bool EnchantConstructMenu::GoesWithSelection(CategoryListEntry* a_entry)
{
    if (a_entry->filterFlag == FilterFlag::EnchantWeapon) {
        if (effects.QSize() == 0 || effects[0]->filterFlag == FilterFlag::EffectWeapon) {
            return true;
        }
    } else if (a_entry->filterFlag == FilterFlag::EnchantArmor) {
        if (effects.QSize() == 0 || effects[0]->filterFlag == FilterFlag::EffectArmor) {
            return true;
        }
    } else if (a_entry->filterFlag == FilterFlag::EffectWeapon) {
        if (!item || item->filterFlag == FilterFlag::EnchantWeapon) {
            return true;
        }
    } else if (a_entry->filterFlag == FilterFlag::EffectArmor) {
        if (!item || item->filterFlag == FilterFlag::EnchantArmor) {
            return true;
        }
    } else {
        return true;
    }
    return false;
}

// Whether an entry of the list can be selected together with what is selected already. Armor must also have one of the
// keywords that the enchantment asks for. Shows a message when it cannot, if that is wanted.
bool EnchantConstructMenu::Function928d50(std::uint32_t a_index, bool a_notify)
{
    bool allowed = true;
    if (a_index >= listEntries.QSize()) {
        return false;
    }
    CategoryListEntry* const entry = listEntries[a_index].get();
    if (entry->filterFlag == FilterFlag::EnchantArmor) {
        if (effects.QSize()) {
            TESBoundObject* const object = static_cast<ItemChangeEntry*>(entry)->data->object;
            if (object->formType == FormType::Armor) {
                TESObjectARMO* const armor = static_cast<TESObjectARMO*>(object);
                for (std::uint32_t i = 0; i < effects.QSize(); ++i) {
                    const bool fits = armor->keywords.HasKeywordOf(effects[i]->data->wornRestrictions);
                    allowed = allowed && fits;
                }
            }
        }
    }
    if (entry->filterFlag == FilterFlag::EffectArmor && item && item->filterFlag == FilterFlag::EnchantArmor) {
        TESBoundObject* const object = item->data->object;
        if (object->formType == FormType::Armor) {
            TESObjectARMO* const armor = static_cast<TESObjectARMO*>(object);
            const bool fits = armor->keywords.HasKeywordOf(static_cast<EnchantmentEntry*>(entry)->data->wornRestrictions);
            allowed = allowed && fits;
        }
    }
    return (allowed && GoesWithSelection(entry)) || Refuse(a_notify);
}
