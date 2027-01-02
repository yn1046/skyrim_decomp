// Source exposure: mixed (the Fallout 4 sibling decompilation; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1424c0000_8_f2.cpp:154
// Owner11fc6c0, Callee11fc480, CirclePoint, NavXY, FlatCircle, CircleSegment, CircleContact, CircleIntersections, NoContact, Tangent, TwoCrossings: from Owner11fc6c0_11fc6c0.h, labelled there
// PlanePoint, x, y, start, end, delta, swapAxes, slope, intercept, norm, discriminant, root, found: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// SwapCoordinates (swapCoordinates in the sibling), SetPoint, SetFraction, kMinRadius, kTangentTolerance, toOrigin, scale, inverseDeltaX, inverseNorm, touch, right, left, oldSecond: GUESS(low)
// a_x, a_y, a_point, a_other, a_scale, a_first, a_second, a_contact, a_start, a_inverseDeltaX, a_circle, a_segment, a_hits: GUESS(low)
#pragma once

#include "Owner11fc6c0_11fc6c0.h"

// A point or direction in the plane of the circle that can be calculated with; NavXY only stores one.
struct PlanePoint
{
    // Takes the two coordinates.
    PlanePoint(float a_x, float a_y) : x(a_x), y(a_y)
    {}
    // Leaves out the height of a point in space.
    explicit PlanePoint(const CirclePoint& a_point) : x(a_point.x), y(a_point.y)
    {}

    // Moves the point by an offset.
    PlanePoint& operator+=(const PlanePoint& a_other)
    {
        x += a_other.x;
        y += a_other.y;
        return *this;
    }
    // Gives the way from the other point to this one.
    PlanePoint operator-(const PlanePoint& a_other) const
    {
        return PlanePoint(x - a_other.x, y - a_other.y);
    }
    // Scales both coordinates.
    PlanePoint& operator*=(float a_scale)
    {
        x *= a_scale;
        y *= a_scale;
        return *this;
    }

    float x;  // 00
    float y;  // 04
};
static_assert(sizeof(PlanePoint) == 0x8, "PlanePoint size");
