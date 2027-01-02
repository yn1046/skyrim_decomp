// Source exposure: mixed (the Fallout 3 sibling decompilation; merged units; community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: adapted from momusdigital/f3_decomp@f5bac1b5 (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/havok/physics/collide/agent/convexagent/gjk/hkpgskbaseagent.cpp:901
// Recipe: reconstruction/recipes/msvc-19.00.23918-o2-fpfast-noeh-root-includes.json
// Recipe reason: Havok is built with the older compiler; the merged test beside this one, unmapped/support/Convex_cc25c0.cpp, has the same setting.
// 0xcc27f0 TestGsk
// Adapted bodies: TestGsk.
#include "FreeFunction_cc27f0.h"

// Reports the two bodies to the collector when their convex shapes overlap, or when the search finds no distance between
// them. The search measures the distance of the shapes without their rounding radii. The collision input is not needed.
void TestGsk(hkpCdBody* a_bodyA, hkpCdBody* a_bodyB, hkpCollisionInput* /*a_input*/, hkpCdBodyPairCollector& a_collector)
{
    hkTimerSplitList(g_timerTestGsk);

    const ConvexShape* shapeA = static_cast<const ConvexShape*>(a_bodyA->shape);
    const ConvexShape* shapeB = static_cast<const ConvexShape*>(a_bodyB->shape);

    const hkTransform* motionA = static_cast<const hkTransform*>(a_bodyA->motion);
    const hkTransform* motionB = static_cast<const hkTransform*>(a_bodyB->motion);
    hkTransform        aFromB;  // the place of the second body as the first one sees it
    aFromB.SetMulInverseMul(*motionA, *motionB);

    GskStartCache cache;
    if (shapeB->type == kShapeTypeTriangle) {
        cache.InitTriangle(shapeA, shapeB, aFromB);
    } else {
        cache.Init(shapeA, shapeB, aFromB);
    }

    GskSolver solver;
    solver.Initialize(*shapeA, *shapeB, cache, kPenetrationSearch);
    __m128    normalAndDistance;  // the distance is the last component
    const int status = solver.Solve(*shapeA, *shapeB, aFromB, normalAndDistance);

    hkTimerSplitList(g_timerEnd);

    if (status == kDistanceFound) {
        // Each radius brings the rounded surfaces closer together.
        const float distance = normalAndDistance.m128_f32[3] - shapeA->radius - shapeB->radius;
        if (distance < 0.0f) {
            a_collector.AddCdBodyPair(*a_bodyA, *a_bodyB);
        }
    } else {
        a_collector.AddCdBodyPair(*a_bodyA, *a_bodyB);
    }
}
