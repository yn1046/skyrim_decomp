// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations, through bsshader/State_ea270.h; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Recipe: reconstruction/recipes/o2-fpfast.json
// 0x101d400 BSGraphics::State::CalculateCameraViewProj
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141d20000_1_f2.cpp:7
// Adapted bodies: CalculateCameraViewProj
#include "State_101d400.h"

// Builds the view and projection matrices of a camera from its axes and frustum, and their product.
void BSGraphics::State::CalculateCameraViewProj(XMMATRIX& a_view, XMMATRIX& a_projection, XMMATRIX& a_viewProjection,
                                                const NiPoint3& a_forward, const NiPoint3& a_up,
                                                const NiPoint3& a_right, const NiFrustum& a_frustum) const
{
    // The camera axes are the columns of the view matrix, which only rotates: the position is left out.
    a_view.r[0].m128_f32[0] = a_right.x;
    a_view.r[0].m128_f32[1] = a_up.x;
    a_view.r[0].m128_f32[2] = a_forward.x;
    a_view.r[0].m128_f32[3] = 0.0f;

    a_view.r[1].m128_f32[0] = a_right.y;
    a_view.r[1].m128_f32[1] = a_up.y;
    a_view.r[1].m128_f32[2] = a_forward.y;
    a_view.r[1].m128_f32[3] = 0.0f;

    a_view.r[2].m128_f32[0] = a_right.z;
    a_view.r[2].m128_f32[1] = a_up.z;
    a_view.r[2].m128_f32[2] = a_forward.z;
    a_view.r[2].m128_f32[3] = 0.0f;

    a_view.r[3].m128_f32[0] = 0.0f;
    a_view.r[3].m128_f32[1] = 0.0f;
    a_view.r[3].m128_f32[2] = 0.0f;
    a_view.r[3].m128_f32[3] = 1.0f;

    const float width = a_frustum.fRight - a_frustum.fLeft;
    const float horizontalSum = a_frustum.fRight + a_frustum.fLeft;
    const float height = a_frustum.fTop - a_frustum.fBottom;
    const float verticalSum = a_frustum.fTop + a_frustum.fBottom;
    const float inverseDepth = 1.0f / (a_frustum.fFar - a_frustum.fNear);

    // The frustum maps to -1 to 1 in x and y, and to 0 to 1 in depth from the near to the far plane.
    // The projection matrix is written one column after another: x, y, depth and w of the projected point.
    if (a_frustum.bOrtho) {
        // Orthographic: w stays 1, and an off-centre frustum moves the picture by a fixed amount (row 3).
        //   2 / width               0                       0                      0
        //   0                       2 / height              0                      0
        //   0                       0                       1 / depth              0
        //   -horizontalSum / width  -verticalSum / height   -near / depth          1
        a_projection.r[0].m128_f32[0] = 2.0f / width;
        a_projection.r[1].m128_f32[0] = 0.0f;
        a_projection.r[2].m128_f32[0] = 0.0f;
        a_projection.r[3].m128_f32[0] = -horizontalSum / width;

        a_projection.r[0].m128_f32[1] = 0.0f;
        a_projection.r[1].m128_f32[1] = 2.0f / height;
        a_projection.r[2].m128_f32[1] = 0.0f;
        a_projection.r[3].m128_f32[1] = -verticalSum / height;

        a_projection.r[0].m128_f32[2] = 0.0f;
        a_projection.r[1].m128_f32[2] = 0.0f;
        a_projection.r[2].m128_f32[2] = inverseDepth;
        a_projection.r[3].m128_f32[2] = -(a_frustum.fNear * inverseDepth);

        a_projection.r[0].m128_f32[3] = 0.0f;
        a_projection.r[1].m128_f32[3] = 0.0f;
        a_projection.r[2].m128_f32[3] = 0.0f;
        a_projection.r[3].m128_f32[3] = 1.0f;
    } else {
        // Perspective: w becomes the distance along the view direction, so the off-centre terms scale with it (row 2).
        //   2 / width               0                       0                      0
        //   0                       2 / height              0                      0
        //   -horizontalSum / width  -verticalSum / height   far / depth            1
        //   0                       0                       -near * far / depth    0
        a_projection.r[0].m128_f32[0] = 2.0f / width;
        a_projection.r[1].m128_f32[0] = 0.0f;
        a_projection.r[2].m128_f32[0] = -horizontalSum / width;
        a_projection.r[3].m128_f32[0] = 0.0f;

        a_projection.r[0].m128_f32[1] = 0.0f;
        a_projection.r[1].m128_f32[1] = 2.0f / height;
        a_projection.r[2].m128_f32[1] = -verticalSum / height;
        a_projection.r[3].m128_f32[1] = 0.0f;

        a_projection.r[0].m128_f32[2] = 0.0f;
        a_projection.r[1].m128_f32[2] = 0.0f;
        a_projection.r[2].m128_f32[2] = a_frustum.fFar * inverseDepth;
        a_projection.r[3].m128_f32[2] = -(a_frustum.fNear * a_frustum.fFar * inverseDepth);

        a_projection.r[0].m128_f32[3] = 0.0f;
        a_projection.r[1].m128_f32[3] = 0.0f;
        a_projection.r[2].m128_f32[3] = 1.0f;
        a_projection.r[3].m128_f32[3] = 0.0f;
    }

    a_viewProjection = MatrixMultiply(a_view, a_projection);
}
