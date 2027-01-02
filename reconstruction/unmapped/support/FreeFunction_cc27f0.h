// Source exposure: mixed (the Fallout 3 sibling decompilation; merged units; community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: adapted from momusdigital/f3_decomp@f5bac1b5 (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/havok/physics/collide/agent/convexagent/gjk/hkpgskbaseagent.cpp:901
// TestGsk, shapeA, shapeB, cache: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0)
// ConvexShape, GskStartCache, GskSolver, kPenetrationSearch, kDistanceFound, g_timerTestGsk, g_timerEnd, motionA, motionB, aFromB, solver, status, normalAndDistance, distance, a_bodyA, a_bodyB, a_input, a_collector: GUESS(low)
// kShapeTypeTriangle: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); hkpShapeType::kTriangle there
// Convex_cc25c0, Shape, Cache, Solver: from unmapped/support/Convex_cc25c0.h; hkpCdBodyPairCollector: from bshavok/hkpConvexListAgent_c8c630.h; labelled there
#pragma once

#include <cstdint>

#include "bshavok/hkpConvexListAgent_c8c630.h"
#include "unmapped/support/Convex_cc25c0.h"

// The parts of the merged agent view that this test shares with it.
using ConvexShape = Convex_cc25c0::Shape;
using GskStartCache = Convex_cc25c0::Cache;
using GskSolver = Convex_cc25c0::Solver;

// The value of hkpShape::type for a triangle.
constexpr std::int32_t kShapeTypeTriangle = 3;
// The solver mode that TestGsk and Convex_cc25c0::Test use.
constexpr int kPenetrationSearch = 1;
// The solver's result when it has found a distance between the shapes.
constexpr int kDistanceFound = 0;

extern const char g_timerTestGsk[];  // the name of this function's timer
extern const char g_timerEnd[];      // the mark that ends a timer

void TestGsk(hkpCdBody* a_bodyA, hkpCdBody* a_bodyB, hkpCollisionInput* a_input, hkpCdBodyPairCollector& a_collector);  // compared: 0xcc27f0
