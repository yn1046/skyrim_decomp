// Source exposure: mixed (CommonLibSSE-NG declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// GPoint, GPointF, x, y: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// GPoint::GPoint, GPoint::operator=, T, a_x, a_y, a_other: GUESS(low); the community declaration has neither
// Functiond3cf90, a_point, kTwipsPerPixel: GUESS(low); the 32-bit integer function in front of it at 0xd3cf80 also multiplies by 20
#pragma once

// A point with two coordinates. Declared again: the merged GPointF in thirdparty/scaleform/GFxMovieRoot.h is a plain
// struct without a constructor, and a plain struct of this size is returned by value, not through the caller's memory.
template <class T>
class GPoint
{
public:
    GPoint() = default;
    // Sets both coordinates.
    GPoint(T a_x, T a_y) : x(a_x), y(a_y) {}

    // Copies each coordinate in turn.
    GPoint& operator=(const GPoint& a_other)
    {
        x = a_other.x;
        y = a_other.y;
        return *this;
    }

    T x;  // 00
    T y;  // 04 for float
};

using GPointF = GPoint<float>;
static_assert(sizeof(GPointF) == 0x8, "GPointF size");

// Returns the point with both coordinates multiplied by 20, presumably pixels turned into twips.
GPointF Functiond3cf90(const GPointF& a_point);  // compared: 0xd3cf90
