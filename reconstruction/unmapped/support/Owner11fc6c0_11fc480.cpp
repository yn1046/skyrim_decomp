// Source exposure: mixed (the Fallout 4 sibling decompilation; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1424c0000_8_f2.cpp:154
// Adapted bodies: the line and circle function at the sibling's 0x1424c8830, swapCoordinates, PlanePoint::operator+=, PlanePoint::operator-, PlanePoint::operator*=
// 0x11fc480 Owner11fc6c0::Callee11fc480
// Recipe: reconstruction/recipes/o2-fpfast.json
#include "Owner11fc6c0_11fc480.h"

#include <cmath>

// A smaller circle counts as having no crossings.
constexpr float kMinRadius = 0.001f;
// How far the discriminant may be from zero for a line that only touches the circle.
constexpr float kTangentTolerance = 0.001f;

// Exchanges two coordinates.
inline void SwapCoordinates(float& a_first, float& a_second)
{
    const float oldSecond = a_second;
    a_second = a_first;
    a_first = oldSecond;
}

// Stores the place of a crossing.
inline void SetPoint(CircleContact& a_contact, const PlanePoint& a_point)
{
    a_contact.point.x = a_point.x;
    a_contact.point.y = a_point.y;
}

// Notes how far along the segment a crossing lies: 0 at its start, 1 at its end.
inline void SetFraction(CircleContact& a_contact, const PlanePoint& a_start, float a_inverseDeltaX)
{
    a_contact.fraction = (a_contact.point.x - a_start.x) * a_inverseDeltaX;
}

// Finds where the endless line through the segment crosses or touches the circle, seen from above, and returns whether it
// does; a circle that is too small is never hit. The places it stores are relative to the centre of the circle and in
// units of its radius. The ends of the segment must differ in the plane, which is not tested here.
bool Owner11fc6c0::Callee11fc480(const FlatCircle& a_circle, const CircleSegment& a_segment, CircleIntersections& a_hits)
{
    bool found = false;
    a_hits.kind = NoContact;
    if (a_circle.radius >= kMinRadius) {
        // Move and scale the line so that the circle becomes the unit circle around the origin.
        PlanePoint start(a_segment.start);
        PlanePoint end(a_segment.end);
        PlanePoint toOrigin(-a_circle.center.x, -a_circle.center.y);
        start += toOrigin;
        end += toOrigin;
        const float scale = 1.0f / a_circle.radius;
        start *= scale;
        end *= scale;

        // Exchange the axes of a steep line so that its slope stays finite.
        PlanePoint delta = end - start;
        const bool swapAxes = std::fabs(delta.x) < std::fabs(delta.y);
        if (swapAxes) {
            SwapCoordinates(delta.x, delta.y);
            SwapCoordinates(start.x, start.y);
        }

        // Put y = slope * x + intercept into x * x + y * y = 1 and solve for x.
        const float inverseDeltaX = 1.0f / delta.x;
        const float slope = delta.y * inverseDeltaX;
        const float intercept = start.y - slope * start.x;
        const float norm = 1.0f + slope * slope;
        const float discriminant = norm - intercept * intercept;
        if (discriminant >= -kTangentTolerance) {
            found = true;
            if (discriminant < kTangentTolerance) {
                const float inverseNorm = 1.0f / norm;
                a_hits.kind = Tangent;
                PlanePoint touch(-(intercept * slope), intercept);
                touch *= inverseNorm;
                SetPoint(a_hits.contacts[0], touch);
                SetFraction(a_hits.contacts[0], start, inverseDeltaX);
            } else {
                const float inverseNorm = 1.0f / norm;
                a_hits.kind = TwoCrossings;
                const float      root = std::sqrt(discriminant);
                const PlanePoint right((root - intercept * slope) * inverseNorm, (root * slope + intercept) * inverseNorm);
                const PlanePoint left((-(intercept * slope) - root) * inverseNorm, (intercept - root * slope) * inverseNorm);
                // The crossing that the segment's direction meets first comes first.
                if (delta.x < 0.0f) {
                    SetPoint(a_hits.contacts[0], right);
                    SetPoint(a_hits.contacts[1], left);
                } else {
                    SetPoint(a_hits.contacts[0], left);
                    SetPoint(a_hits.contacts[1], right);
                }
                SetFraction(a_hits.contacts[0], start, inverseDeltaX);
                SetFraction(a_hits.contacts[1], start, inverseDeltaX);
            }
        }
        // Exchange the axes back. This touches unused contacts too; a_hits.kind tells the caller which ones are valid.
        if (swapAxes) {
            SwapCoordinates(a_hits.contacts[0].point.x, a_hits.contacts[0].point.y);
            SwapCoordinates(a_hits.contacts[1].point.x, a_hits.contacts[1].point.y);
        }
    }
    return found;
}
