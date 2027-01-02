// Source exposure: mixed (community headers, CrashLogger PDB names and Skyrim LE symbol map through the included headers; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the script declarations are the included ones.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// ScriptRectangleIntersection, a_call: GUESS(low); the image registers the function under the script name intersection
// RectOverlap_da68b0, Overlaps, Intersect, HasArea, hasArea, Clear, a_other, a_result: GUESS(low)
// Rect_da6250, GASFnCall: from unmapped/support/FreeFunction_da6250.h and its includes, labelled there
// Adapted bodies: CollectedPtr::~CollectedPtr of GASFnCall_d0c840.h is shaped like CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/G/GPtr.h:77 (MIT)
#pragma once

#include "../../unmapped/support/FreeFunction_da6250.h"
#include "../../unmapped/support/FreeFunction_da9060.h"
#include "FreeFunction_da8620.h"

// The edges of a rectangle with the steps that the overlap functions share.
struct RectOverlap_da68b0 : Rect_da6250
{
    // Rectangles that only touch overlap as well.
    bool Overlaps(const RectOverlap_da68b0& a_other) const
    {
        return bottom >= a_other.top && a_other.bottom >= top && a_other.right >= left && right >= a_other.left;
    }

    // Stores the common part of two rectangles; without one a_result stays as it is.
    void Intersect(const RectOverlap_da68b0& a_other, RectOverlap_da68b0* a_result) const
    {
        if (Overlaps(a_other)) {
            a_result->left = left > a_other.left ? left : a_other.left;
            a_result->right = right > a_other.right ? a_other.right : right;
            a_result->top = top > a_other.top ? top : a_other.top;
            a_result->bottom = bottom > a_other.bottom ? a_other.bottom : bottom;
        }
    }

    // False when the width or the height is zero.
    bool HasArea() const
    {
        bool hasArea = true;
        if (right - left == 0 || bottom - top == 0) {
            hasArea = false;
        }
        return hasArea;
    }

    // Makes all four edges zero.
    void Clear() { *this = RectOverlap_da68b0(); }
};

// The script function Rectangle.intersection.
void ScriptRectangleIntersection(const GASFnCall& a_call);  // compared: 0xda68b0
