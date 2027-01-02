// Source exposure: mixed (the public Fallout 4 decompilation f4_decomp; f3_decomp and CommonLibSSE, only named by the origin check; community headers; merged headers of this repository; the pinned image listing).
// Code origin: declarations follow the cited sibling file and the community headers; offsets and the order of the stores come from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: NiMatrix3::TransposeMultiply, from the cited sibling file (CC0-1.0); MakeZRotation and Inverse(NiMatrix3&) as in the merged unmapped/support/FreeFunction_120e350.h and gamebryo/nimain/NiTransform_6bdfd0.h
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140c80000_6_f2.cpp:12
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1403b0000_e_f4.cpp:54 resembles NiMatrix3::operator= (found by the origin check; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140e90000_e_o2.cpp:52 resembles NiMatrix3::GetRow (found by the origin check; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_00760000_o2.cpp:105407 resembles NiMatrix3::SetRow (found by the origin check; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004c0000_o2_2.cpp:1664 resembles NiMatrix3::MakeZRotation (found by the origin check; nothing was adapted from it; CC0-1.0)
// Community source: powerof3/CommonLibSSE@654e55f src/RE/N/NiMatrix3.cpp:159 resembles NiMatrix3::MakeZRotation (found by the origin check; not opened; nothing was adapted from it; GPL-3.0)
// NiMatrix3, entry, a_rhs, a_point, a_angle: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); the merged NiTransform_6bdfd0.h inverts one entry at a time, here it goes by rows
// MakeZRotation, TransposeMultiply, heading, position: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// Context5e50c0: GUESS(low); the name of the merged unit that calls this function, which has it as score5e50c0
// GetScore, GetRow, SetRow, Inverse, a_row, a_values, a_dest, unk00, sine, cosine, inverse, determinant, inverseDeterminant, row, column: GUESS(low)
// NiPoint3: from the included header, labelled there
#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>

#include "FreeFunction_5e50c0.h"
#include "../../../../reconstruction/gamebryo/nimain/NiPoint3_f23b90.h"

class NiMatrix3
{
public:
    // Copies one row at a time.
    NiMatrix3& operator=(const NiMatrix3& a_rhs)
    {
        for (int row = 0; row < 3; ++row) {
            SetRow(row, a_rhs.GetRow(row));
        }
        return *this;
    }

    NiPoint3 GetRow(int a_row) const { return NiPoint3(entry[a_row][0], entry[a_row][1], entry[a_row][2]); }

    void SetRow(int a_row, const NiPoint3& a_values)
    {
        entry[a_row][0] = a_values.x;
        entry[a_row][1] = a_values.y;
        entry[a_row][2] = a_values.z;
    }

    // Makes this the rotation about the z axis by an angle in radians.
    void MakeZRotation(float a_angle)
    {
        const float sine = std::sin(a_angle);
        const float cosine = std::cos(a_angle);
        entry[0][0] = cosine;
        entry[0][1] = sine;
        entry[0][2] = 0.0f;
        entry[1][0] = -sine;
        entry[1][1] = cosine;
        entry[1][2] = 0.0f;
        entry[2][0] = 0.0f;
        entry[2][1] = 0.0f;
        entry[2][2] = 1.0f;
    }

    // Writes the inverse to a_dest. A matrix that is nearly singular leaves its unscaled adjugate there.
    void Inverse(NiMatrix3& a_dest) const
    {
        a_dest.SetRow(0, NiPoint3(entry[1][1] * entry[2][2] - entry[1][2] * entry[2][1],
                             entry[0][2] * entry[2][1] - entry[0][1] * entry[2][2],
                             entry[0][1] * entry[1][2] - entry[0][2] * entry[1][1]));
        a_dest.SetRow(1, NiPoint3(entry[1][2] * entry[2][0] - entry[1][0] * entry[2][2],
                             entry[0][0] * entry[2][2] - entry[0][2] * entry[2][0],
                             entry[0][2] * entry[1][0] - entry[0][0] * entry[1][2]));
        a_dest.SetRow(2, NiPoint3(entry[1][0] * entry[2][1] - entry[1][1] * entry[2][0],
                             entry[0][1] * entry[2][0] - entry[0][0] * entry[2][1],
                             entry[0][0] * entry[1][1] - entry[0][1] * entry[1][0]));

        const float determinant =
            entry[0][0] * a_dest.entry[0][0] + entry[0][1] * a_dest.entry[1][0] + entry[0][2] * a_dest.entry[2][0];
        if (std::fabs(determinant) > 1e-6f) {
            const float inverseDeterminant = 1.0f / determinant;
            for (int row = 0; row < 3; ++row) {
                for (int column = 0; column < 3; ++column) {
                    a_dest.entry[row][column] *= inverseDeterminant;
                }
            }
        }
    }

    NiMatrix3 Inverse() const
    {
        NiMatrix3 inverse;
        inverse = *this;
        Inverse(inverse);
        return inverse;
    }

    // Multiplies a point by the transposed matrix, which turns it the other way round when the matrix is a rotation.
    NiPoint3 TransposeMultiply(const NiPoint3& a_point) const
    {
        return NiPoint3(entry[0][0] * a_point.x + entry[1][0] * a_point.y + entry[2][0] * a_point.z,
            entry[0][1] * a_point.x + entry[1][1] * a_point.y + entry[2][1] * a_point.z,
            entry[0][2] * a_point.x + entry[1][2] * a_point.y + entry[2][2] * a_point.z);
    }

    float entry[3][3];  // 00
};
static_assert(sizeof(NiMatrix3) == 0x24, "NiMatrix3 size");

// What places are picked for. Partial view.
struct Context5e50c0
{
    float GetScore(const NiPoint3& a_point) const;  // compared: 0x5e3f80

    std::uint8_t unk00[0x50];  // 00
    float        heading;      // 50; in radians, about the z axis
    NiPoint3     position;     // 54
};
static_assert(offsetof(Context5e50c0, heading) == 0x50, "Context5e50c0::heading offset");
static_assert(offsetof(Context5e50c0, position) == 0x54, "Context5e50c0::position offset");
