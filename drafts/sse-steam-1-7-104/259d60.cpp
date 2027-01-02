// Near miss: 100.0% | other
// Source exposure: mixed (the public New Vegas and Fallout 4 decompilations fnv_decomp and f4_decomp; community declarations; CrashLogger PDB names; sibling symbol map names; sibling game-code declarations through the included header; the pinned image listing).
// Code origin: both functions follow the cited sibling functions; the order of the steps comes from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x259d60 TESRegionPointList::Add
// Adapted bodies: Add and SelfIntersects, from the cited files (CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout_shared/region system/tesregionpointlist.cpp:225
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout_shared/region system/tesregionpointlist.cpp:426 (SelfIntersects)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140290000_7_f2.cpp:45
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140290000_8_o2.cpp:166 (SelfIntersects)
// current, next, other, nextOther, quitOther: GUESS(low)
#include "include/259d60/TESRegionPointList_259d60.h"

// Tells whether two sides of the outline that do not touch cross each other. The line from the last point back to the
// first one counts only when the polygon is to be closed.
inline bool TESRegionPointList::SelfIntersects(bool a_closePolygon) const
{
    if (iCount < 4) {
        return false;
    }
    const BSSimpleList<TESRegionPoint*>* current = this;
    const BSSimpleList<TESRegionPoint*>* next = current->Next();
    while (next->Next()) {
        const BSSimpleList<TESRegionPoint*>* other = next->Next();
        const BSSimpleList<TESRegionPoint*>* nextOther = other ? other->m_pkNext : nullptr;
        bool quitOther = false;
        do {
            if (!nextOther) {
                if (a_closePolygon && current != this) {
                    nextOther = this;
                }
                quitOther = true;
            }
            if (current && next && other && nextOther &&
                TESRegionPoint::LineSegmentsIntersect(current->m_item, next->m_item, other->m_item, nextOther->m_item)) {
                return true;
            }
            other = nextOther;
            if (nextOther) {
                nextOther = nextOther->m_pkNext;
            }
        } while (!quitOther);
        current = next;
        next = next->Next();
    }
    return false;
}

// Puts a point at the start of the outline and widens the bounds. A point is refused when it is nearer than the given
// distance to the one at the start, or when a side of the outline would then cross another one.
bool TESRegionPointList::Add(TESRegionPoint* a_point, float a_maxDelta)
{
    if (!a_point) {
        return false;
    }
    if (m_item && m_item->GetDistanceSquared(a_point) < a_maxDelta * a_maxDelta) {
        return false;
    }
    AddHead(a_point);
    if (SelfIntersects(false)) {
        RemoveHead(nullptr, nullptr);
        return false;
    }
    ++iCount;
    if (a_point->point.x < minimums.x) {
        minimums.x = a_point->point.x;
    }
    if (a_point->point.y < minimums.y) {
        minimums.y = a_point->point.y;
    }
    if (a_point->point.x > maximums.x) {
        maximums.x = a_point->point.x;
    }
    if (a_point->point.y > maximums.y) {
        maximums.y = a_point->point.y;
    }
    return true;
}
