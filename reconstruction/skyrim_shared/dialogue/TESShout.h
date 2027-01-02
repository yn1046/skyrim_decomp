// Source exposure: mixed (binary-analysis of the pinned image, community-headers).
// Code origin: original reconstruction from the pinned image listing; declarations from CommonLibSSE-NG as labelled below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Layout of the bases between TESForm and the variations is not claimed. Adapted bodies: none declared.
// TESShout, TESShout::VariationID, kOne, kTwo, kThree, kTotal, TESShout::Variation, ::variations, ::GetKnown, Variation::word, ::spell, ::recoveryTime: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESWordOfPower: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); only the TESForm base is needed
// SpellItem: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); forward declaration
// TESShout::unk20, TESShout::Function387df0, TESShout::Variation::GetSpell, TESShout::GetVariationSpell, a_index: GUESS(low); unk20 stands for the bases from 0x20 to 0x5F
#pragma once

#include <cstddef>
#include <cstdint>

#include "../forms/TESForm.h"

class SpellItem;

class TESWordOfPower : public TESForm {
};

class TESShout : public TESForm {
public:
    enum VariationID : std::size_t {
        kOne   = 0,
        kTwo   = 1,
        kThree = 2,
        kTotal = 3
    };

    struct Variation {
        TESWordOfPower* word;          // 00
        SpellItem*      spell;         // 08
        float           recoveryTime;  // 10

        // Returns the spell associated with this word variation.
        SpellItem* GetSpell() const { return spell; }
    };
    static_assert(sizeof(Variation) == 0x18, "layout");

    bool         GetKnown() const override;  // 17
    std::int32_t Function387df0() const;     // callee at 0x387df0

    // Returns the spell for the given variation index, or null out of range.
    SpellItem* GetVariationSpell(std::size_t a_index) const
    {
        // BUG: original off-by-one checks <= kTotal (3) instead of < kTotal against variations[kTotal] (same bound in 0x6d8df0); callers passing 0..2 stay in bounds.
        return a_index <= kTotal ? variations[a_index].GetSpell() : nullptr;
    }

    std::uint8_t unk20[0x40];         // 20
    Variation    variations[kTotal];  // 60
};
static_assert(sizeof(TESShout) == 0xA8, "layout");
