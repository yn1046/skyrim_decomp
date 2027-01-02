// Source exposure: mixed (community declarations; CrashLogger PDB names; 2013 map names; sibling sources f4_decomp and fo4-private through the merged headers; the executable's run-time type information; the pinned image listing).
// Code origin: written from the pinned image listing; the helpers named below are adapted from merged headers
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
// CategoryVisitor, kNoCategory, unk30, category, bench, recipes, recipe, place, form, item, entry, keywords, visitor, categoryList: GUESS(low)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2.json
// 0x924540 CraftingSubMenus::ConstructibleObjectMenu::PopulateEntryList
// CI hash: 0x924540 ?PopulateEntryList@ConstructibleObjectMenu@CraftingSubMenus@@QEAAXXZ
#include "ConstructibleObjectMenu_924540.h"

namespace
{
    // Looks for the category of an item among its keywords, and stops at the first keyword that has one.
    struct CategoryVisitor
    {
        static constexpr std::uint32_t kNoCategory = 0xFFFFFFFF;

        explicit CategoryVisitor(const CategoryMap& a_categories) : categories(a_categories), unk30(0), category(kNoCategory) {}

        BSContainer::ForEachResult operator()(const BGSKeyword* a_keyword) const
        {
            categories.Find(a_keyword->formID, category);
            return category != kNoCategory ? BSContainer::ForEachResult::kStop : BSContainer::ForEachResult::kContinue;
        }

        CategoryMap           categories;  // 00
        std::uint64_t         unk30;       // 30
        mutable std::uint32_t category;    // 38; the visit itself is a const call
    };
}

// Fills the list of recipes with those that can be made at the menu's piece of furniture, sorts them, gives each the
// filter of its item's category and hands the list to the script side of the menu.
void CraftingSubMenus::ConstructibleObjectMenu::PopulateEntryList()
{
    entries.ReleaseStorage();

    TESFurniture* const              bench = furniture;
    BSTArrayWithPositions<TESForm*>& recipes = g_dataHandler219ded8->formArrays[static_cast<std::size_t>(kConstructibleObjectFormType)];
    for (BSTArrayPosition<TESForm*> place = recipes.Begin(); place != recipes.End(); ++place) {
        TESForm* const form = *place;
        if (form && form->formType == kConstructibleObjectFormType) {
            BGSConstructibleObject* const recipe = static_cast<BGSConstructibleObject*>(form);
            if (recipe->createdItem && recipe->CanBeCreatedOnWorkbench(bench, true)) {
                entries.AddFromArgument(recipe);
            }
        }
    }

    entries.Sort(Function91fa20);

    for (BSTArrayPosition<ItemEntry> place = entries.Begin(); place != entries.End(); ++place) {
        ItemEntry& entry = *place;
        if (entry.constructibleObject) {
            TESForm* const item = entry.constructibleObject->GetCreatedItem();
            if (item->formType == kAlchemyItemFormType && static_cast<MagicItem*>(item)->IsFood()) {
                entry.filterFlag = kFoodFilter;
            } else if (const BGSKeywordForm* const keywords = entry.constructibleObject->GetCreatedItem()->GetKeywordForm()) {
                const CategoryVisitor visitor(categories);
                keywords->ForEachKeyword(visitor);
                if (visitor.category <= kLastFilterBit) {
                    entry.filterFlag = 1u << visitor.category;
                } else {
                    entry.filterFlag = kOtherFilter;
                }
            }
        }
    }

    Function9180d0(entries);

    GFxValue categoryList;
    craftingMenu.GetMember(g_string1973b00, &categoryList);
    if (categoryList.IsObject()) {
        categoryList.Invoke(g_string196f638, nullptr, nullptr, 0);
    }
    Function918c30(entries, false);
    Function9283d0();
}
