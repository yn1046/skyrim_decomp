// Source exposure: mixed (the pinned image and the accepted projection routine in FreeFunction_d01ba0.cpp).
// Code origin: adapted from the adjacent projection routine in FreeFunction_d01ba0.cpp using the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: MatrixSetPerspectiveProjSimple_d01ba0 from FreeFunction_d01ba0.cpp with a positive depth span and a negated translation.
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2.json
// 0xd01980 SetOrthographicProjection
// CI hash: 0xd01980 ?SetOrthographicProjection@@YAXPEAY133MMMMM@Z
#include <cstring>
#include "FreeFunction_d01980.h"

// Set up the orthographic matrix for the given view dimensions and depth range.
void SetOrthographicProjection(Projection* projection, float width, float height, float nearPlane, float farPlane)
{
    std::memset(*projection, 0, sizeof(*projection));
    const float depth = farPlane - nearPlane;
    auto& m = *projection;
    m[0][0] = 2.0f / width;
    m[1][1] = 2.0f / height;
    m[2][2] = 1.0f / depth;
    m[3][2] = -(nearPlane / depth);
    m[3][3] = 1.0f;
}
