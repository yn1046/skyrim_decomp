// Near miss: 100.0% | other
// Source exposure: mixed (the public Fallout 4 decompilation f4_decomp; CrashLogger PDB names; merged headers of this repository; the pinned image listing).
// Code origin: the constructor follows the cited sibling function; the part that makes the child nodes is original, from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x5175a0 BGSTerrainNode::BGSTerrainNode
// Adapted bodies: the constructor and GetLODFlag, from the cited sibling file (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1407c0000_4_f4.cpp:94
// kTerrainManagerContext, context, nextID, half, right, top, nodes: GUESS(low)
#include "include/5175a0/BGSTerrainNode_5175a0.h"

#include <new>

#include "../../reconstruction/bscore/AutoMemContext.h"

// What the memory is counted for while a node is made; the name is a guess.
constexpr std::uint32_t kTerrainManagerContext = 0x55;

inline unsigned BGSTerrainNode::GetLODFlag(unsigned aiLevel)
{
    switch (aiLevel) {
    case 4:
        return 1 << 23;
    case 8:
        return 1 << 24;
    case 16:
        return 1 << 25;
    case 32:
        return 1 << 26;
    case 64:
        return 1 << 27;
    case 128:
        return 1 << 28;
    case 256:
        return 1 << 29;
    case 512:
        return 1 << 30;
    default:
        return 0;
    }
}

// Makes a node of the tree of the distant land, and the nodes below it down to the smallest side that the manager has.
// Nodes that are not larger than the largest side to be shown start without data; the ones of exactly that side are put
// on the manager's list for updates.
// NOTE: original leaves fFade unset.
BGSTerrainNode::BGSTerrainNode(BGSTerrainManager* apManager, BGSTerrainNode* apParent, short asBaseCellX, short asBaseCellY, unsigned aiLevel) :
    manager(apManager), uiNodeState(0)
{
    AutoMemContext context(kTerrainManagerContext);
    const unsigned nextID = manager->uiNodeCount;
    manager->uiNodeCount = nextID + 1;
    nodeNumber = nextID;
    parent = apParent;
    baseCellX = asBaseCellX;
    baseCellY = asBaseCellY;
    pChildren = nullptr;
    if (aiLevel <= manager->maxLevel) {
        SetNodeState(kTerrainStateMask, kTerrainUnloaded);
        SetNodeState(kObjectStateMask, kObjectsUnloaded);
        SetNodeState(kTreeStateMask, kTreesUnloaded);
    } else {
        uiNodeState = 1;
    }
    uiNodeState |= GetLODFlag(aiLevel);
    if (aiLevel > manager->minLevel) {
        // four nodes of half the side cover the square
        const unsigned half = aiLevel >> 1;
        const short right = baseCellX + half;
        const short top = baseCellY + half;
        // the manager gives room for four nodes, or null when its buffer is full
        BGSTerrainNode* nodes = reinterpret_cast<BGSTerrainNode*>(manager->AllotChildNodes());
        if (nodes) {
            pChildren = new (nodes) BGSTerrainNode(manager, this, baseCellX, baseCellY, half);
            new (++nodes) BGSTerrainNode(manager, this, baseCellX, top, half);
            new (++nodes) BGSTerrainNode(manager, this, right, baseCellY, half);
            new (++nodes) BGSTerrainNode(manager, this, right, top, half);
        }
    } else {
        pChildren = nullptr;
    }
    if (aiLevel == manager->maxLevel) {
        manager->updateNodes.Add(this);
    }
}
