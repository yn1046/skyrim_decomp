// Source exposure: mixed (the pinned image and the accepted projection routine in FreeFunction_d01ba0.cpp).
// Code origin: original reconstruction from the pinned image.
// SPDX-License-Identifier: CC0-1.0
// SetOrthographicProjection, Projection, projection, width, height, nearPlane, farPlane, depth, m: GUESS(low)
#pragma once

using Projection = float[4][4];

void SetOrthographicProjection(Projection* projection, float width, float height, float nearPlane, float farPlane);  // compared: 0xd01980
