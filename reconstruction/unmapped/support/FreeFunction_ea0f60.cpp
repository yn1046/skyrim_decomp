// Source exposure: mixed (the pinned image listing; declarations from thirdparty/scaleform/GlyphQueue_e9fc80.h).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2.json
// 0xea0f60 Scaleform::Render::GlyphQueue::packGlyph
// CI hash: 0xea0f60 ?packGlyph@GlyphQueue@Render@Scaleform@@AEAAPEAUGlyphNode@23@IIPEAUGlyphSlot@23@@Z
// 0xea02a0 Scaleform::Render::GlyphQueue::TrySlot
// Adapted bodies: none
#include "FreeFunction_ea0f60.h"

namespace Scaleform
{
    namespace Render
    {
        // Puts a glyph into a slot: gives the spare width of a free slot to a new slot first, and retires a slot that failed too often.
        GlyphNode* GlyphQueue::packGlyph(unsigned int w, unsigned int h, GlyphSlot* slot)
        {
            constexpr unsigned short kMaxFailures = 16;
            constexpr unsigned short kInactive = 0x4000;  // flag in TextureId: the slot is not in ActiveSlots

            GlyphNode* root = slot->pRoot;
            if (root->font == nullptr && slot->w > w * 2) {
                if (root->child == nullptr && root->sibling == nullptr) {
                    // The slot is empty: keep its left part.
                    GlyphSlot* newSlot = initNewSlot(slot->pBand, slot->x + w, slot->w - w);
                    slot->w = static_cast<unsigned short>(w);
                    slot->pRoot->w = static_cast<unsigned short>(w);
                    PushFrontSlotQueue(SlotQueue, newSlot);
                    ++SlotQueueSize;
                    InsertSlotAfter(slot, newSlot);
                    ActiveSlots.PushFront(newSlot);
                } else if (root->sibling == nullptr &&
                           root->h == slot->pBand->h && root->w > w * 2) {
                    // The free root rectangle has the full height: cut it if it touches just one side of the slot.
                    const bool atLeft = (root->x == slot->x);
                    const bool atRight = (root->x + root->w == slot->x + slot->w);
                    if (atLeft != atRight) {
                        unsigned int splitWidth = root->w - w;
                        GlyphSlot*   newSlot;
                        if (atLeft) {
                            newSlot = initNewSlot(slot->pBand, root->x, splitWidth);
                            InsertSlotBefore(slot, newSlot);
                            slot->x = static_cast<unsigned short>(slot->x + splitWidth);
                            root->x = slot->x;
                            root->w = static_cast<unsigned short>(w);
                        } else {
                            newSlot = initNewSlot(slot->pBand, root->x + w, splitWidth);
                            InsertSlotAfter(slot, newSlot);
                            root->w = static_cast<unsigned short>(w);
                        }
                        slot->w = static_cast<unsigned short>(slot->w - splitWidth);
                        PushFrontSlotQueue(SlotQueue, newSlot);
                        ++SlotQueueSize;
                        ActiveSlots.PushFront(newSlot);
                    }
                }
            }

            GlyphNode* packed = PackGlyphInNode_ea0f60(this, w, h, slot->pRoot);
            if (packed == nullptr) {
                ++slot->Failures;
            }
            if (slot->Failures > kMaxFailures) {
                slot->pPrevActive->pNextActive = slot->pNextActive;
                slot->pNextActive->pPrevActive = slot->pPrevActive;
                slot->TextureId |= kInactive;
            } else if (slot->Failures != 0 && packed != nullptr) {
                --slot->Failures;
            }
            return packed;
        }

        // Looks for room for a new glyph image in the active slots and packs it into the first slot that can take it.
        GlyphNode* GlyphQueue::TrySlot(unsigned int w, unsigned int h)
        {
            GlyphSlot* slot = ActiveSlots.Root.pNextActive;
            while (slot != &ActiveSlots.Root) {
                // Packing can take the slot out of the ring, so the walk reads the next one first.
                GlyphSlot* next = slot->pNextActive;
                GlyphNode* packed = packGlyph(w, h, slot);
                if (packed != nullptr) {
                    return packed;
                }
                slot = next;
            }
            return nullptr;
        }
    }
}
