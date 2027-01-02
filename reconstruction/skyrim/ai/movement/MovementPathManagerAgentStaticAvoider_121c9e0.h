// Source exposure: mixed (the pinned image listing; the image's run-time type information; community declarations and sibling code through the included headers; merged neighbour units; CrashLogger PDB names).
// Code origin: original reconstruction from the pinned image listing; the location, state, register and message views follow MovementPathManagerAgentAvoidBox_122fb60.h, whose IMovementPathManagerAgent declares no function to override.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// MovementPathManagerAgentStaticAvoider, MovementPathManagerAgent, IMovementPathManagerAgent, IMovementQueryDeltas, MovementMessageBlocked, MovementMessage, IMovementMessageInterface, IMovementControllerRegisterInterface, IMovementState, BSPathingCell, BSPathingRequest: EXE_RTTI STANDIN; only the members used here are declared, the bases between them are left out
// BSPathingLocation, BSPathingLocation::location, navMeshInfo, navMeshInfoArray, pathingCell, triangle, flags, clientData, BSNavmeshInfo: CRASHLOGGER_PDB(59818@2026.10.24); as in MovementPathManagerAgentAvoidBox_122fb60.h
// IMovementState::DoGetPathingLocation, IMovementMessageInterface::SendMessage: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged MovementPathManagerAgentAvoidBox_122fb60.h and MovementAgentPathFollowerStandard_11d1e20.h
// NiPoint3, NiPoint3::x, NiPoint3::y, NiPoint3::z, operator-=, operator+=, operator*, Unitize: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); NiPoint3 is a partial view
// MovementPathManagerAgentReturnData, AGENT_RESULT: EXE_RTTI; the enum as the merged MovementAgentNullTracker.h names it
// AGENT_CONTINUE, AGENT_FAILED, AGENT_FAILED_NO_PATH: GUESS(low); as in MovementPathManagerAgentAvoidBox_122fb60.h
// MovementPathManagerUpdateData: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in MovementPathManagerAgentAvoidBox_122fb60.h
// request: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in MovementPathManagerAgentStaticAvoider_121c810.h
// errorDistanceThreshold, errorTimeThreshold: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged MovementPathManagerAgentStaticAvoider_121c810.h
// BSPathingAvoidNode, BSPathingAvoidNode::Point1, BSPathingAvoidNode::Point2, BSPathingAvoidNode::fRadius, BSPathingAvoidNode::fCost, BSPathingAvoidNode::eType: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged CombatPath_8d9320.h
// MovementManager, BSTSingletonExplicit, MovementManager::movementBlockedMessage, instance: as in MovementManager_11fd4f0.h, labelled there
// IMovementState::DoGetLocation, IMovementControllerRegisterInterface::GetInterface: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged MovementAgentPathFollowerStandard_11d0ee0.h
// MovementPathManagerAgentStaticAvoider::Update, Slot01, Slot02, Slot03, GetPredictedLocation, unk04, unk0C, unk20, unkB8, unk00, time, result, MovementPathManagerAgentReturnData::location, radius, actorRadius, registerInterface, progress, avoidNodes: GUESS(low)
// g_name3350af0, g_messageInterfaceName3350a40, a_data, a_result, a_location, a_name, a_message, a_point, a_radius, a_cost, a_scale, a_rhs, a_x, a_y, a_z: GUESS(low)
// g_bStaticAvoidanceTriggerMovementBlocked20d4408, g_fAcceptableErrorRatio20d4468, g_fDefaultAvoidNodeCost20d4480, g_fDefaultStaticAvoidNodeRadius20d4498: OBSERVED; the setting's own name string in the image
// BSTSmallArray::data: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); the adapted body, via bscore/BSTSmallArray_7dd8c0.h
// Adapted bodies: BSTSmartPointer copy constructor and destructor with BSTSmartPointerIntrusiveRefCount (via bscore/BSTSmartPointer_194880.h, after bsscript/SkyrimVM_9d7450.h); BSTSmallArray::data (momusdigital/f4_decomp@ac7151ed, the first sibling file below, via bscore/BSTSmallArray_7dd8c0.h); NiPoint3::operator-=, operator+=, operator* and Unitize in the form of CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiPoint3.cpp (MIT)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f90000_6_f4.cpp:132
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/gamebryo2.2/corelibs/nicollision/nihalfspacebv.cpp:176 resembles NiPoint3::operator-= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_005c0000_o2.cpp:25372 resembles NiPoint3::operator-= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed include/NiPoint3.h:113 resembles NiPoint3::operator-= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e include/NiPoint3.h:36 resembles NiPoint3::operator+= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 include/NiPoint3.h:16 resembles NiPoint3::operator+= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed include/NiPoint3.h:112 resembles NiPoint3::operator+= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsshader/bsshaderlightingproperty.cpp:48 resembles NiPoint3::operator* (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bsshader/bsshaderlightingproperty.cpp:417 resembles NiPoint3::operator* (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed include/NiPoint3.h:105 resembles NiPoint3::operator* (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_005c0000_o2.cpp:16789 resembles NiPoint3::Unitize (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140960000_9_f4.cpp:252 resembles NiPoint3::Unitize (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142540000_4_f4_mbstarrayheap-bstarray-nipoint3copy.cpp:73 resembles BSPathingAvoidNode::BSPathingAvoidNode (found by the similarity check after the draft; not opened; nothing was adapted from it; CC0-1.0)
#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>

#include "bscore/BSFixedString.h"
#include "bscore/BSIntrusiveRefCounted.h"
#include "bscore/BSTSmallArray_7dd8c0.h"
#include "bscore/BSTSmartPointer_194880.h"
#include "bsmain/Setting_116fda0.h"
#include "skyrim/ai/movement/IMovementInterface.h"
#include "skyrim/ai/movement/IPipelineStageInterface.h"
#include "skyrim/ai/movement/MovementAgent.h"
#include "unmapped/support/Obj1250cd0_1250cd0.h"

// A point or a direction in the world. Partial view.
struct NiPoint3
{
    // Starts at the origin.
    NiPoint3() : x(0.0f), y(0.0f), z(0.0f) {}
    NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
    // Copies the three coordinates.
    NiPoint3(const NiPoint3& a_rhs) : x(a_rhs.x), y(a_rhs.y), z(a_rhs.z) {}

    NiPoint3& operator-=(const NiPoint3& a_rhs)
    {
        x -= a_rhs.x;
        y -= a_rhs.y;
        z -= a_rhs.z;
        return *this;
    }
    NiPoint3& operator+=(const NiPoint3& a_rhs)
    {
        x += a_rhs.x;
        y += a_rhs.y;
        z += a_rhs.z;
        return *this;
    }
    NiPoint3 operator*(float a_scale) const { return NiPoint3(x * a_scale, y * a_scale, z * a_scale); }

    // Brings the length to one, or to zero for a very short vector.
    void Unitize()
    {
        const float length = std::sqrt(x * x + y * y + z * z);
        if (length > 1e-06f) {
            const float scale = 1.0f / length;
            x *= scale;
            y *= scale;
            z *= scale;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }

    float x;  // 00
    float y;  // 04
    float z;  // 08
};

class BSNavmeshInfo;

class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();  // 00
};

class BSPathingLocation
{
public:
    BSPathingLocation();                                                             // callee at 0x11b65c0
    BSPathingLocation(const NiPoint3& a_location, const BSPathingLocation& a_other);  // callee at 0x11b6950
    ~BSPathingLocation();                                                            // callee at 0x11b6ab0
    BSPathingLocation& operator=(const BSPathingLocation& a_rhs);                    // callee at 0x11b6ae0

    NiPoint3                       location;          // 00
    BSNavmeshInfo*                 navMeshInfo;       // 10
    void*                          navMeshInfoArray;  // 18
    BSTSmartPointer<BSPathingCell> pathingCell;       // 20
    std::uint16_t                  triangle;          // 28
    std::uint8_t                   flags;             // 2A
    std::uint8_t                   clientData;        // 2B
};
static_assert(sizeof(BSPathingLocation) == 0x30, "BSPathingLocation size");

class MovementMessage : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementMessage();  // 00
};

class IMovementMessageInterface : public IMovementInterface
{
public:
    virtual void Slot01();                                                        // 01
    virtual void SendMessage(const BSTSmartPointer<MovementMessage>& a_message);  // 02
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();                // 00
    virtual void  Slot01();                                         // 01
    virtual void  Slot02();                                         // 02
    virtual void* GetInterface(const BSFixedString& a_name) const;  // 03
};

// What the agent asks about its mover.
class IMovementState : public IMovementInterface
{
public:
    virtual void Slot01() const;                                            // 01
    virtual void DoGetPathingLocation(BSPathingLocation& a_location) const;  // 02
    virtual void DoGetLocation(NiPoint3& a_location) const;                 // 03
};

extern const BSFixedString g_messageInterfaceName3350a40;  // rva: 0x3350a40

// What the path manager hands to an agent on each step.
struct MovementPathManagerUpdateData
{
    float         time;   // 00
    std::uint32_t unk04;  // 04
};

// What an agent hands back.
class MovementPathManagerAgentReturnData
{
public:
    // What the path manager does next.
    enum AGENT_RESULT : int
    {
        AGENT_CONTINUE = 0,
        AGENT_FAILED = 1,
        AGENT_FAILED_NO_PATH = 4
    };

    AGENT_RESULT      result;    // 00
    BSPathingLocation location;  // 08
    float             radius;    // 38
};
static_assert(offsetof(MovementPathManagerAgentReturnData, radius) == 0x38, "MovementPathManagerAgentReturnData::radius offset");

// A place that a path keeps away from.
class BSPathingAvoidNode
{
public:
    // One place, as in the merged skyrim/ai/SpectatorPackage_7c1aa0.h.
    BSPathingAvoidNode(NiPoint3 a_point, float a_radius, float a_cost) : Point1(a_point), fRadius(a_radius), fCost(a_cost), eType(0) {}

    NiPoint3      Point1;   // 00
    NiPoint3      Point2;   // 0C
    float         fRadius;  // 18
    float         fCost;    // 1C
    std::uint32_t eType;    // 20
};
static_assert(sizeof(BSPathingAvoidNode) == 0x24, "BSPathingAvoidNode size");

// The request of the current path. Partial view.
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();  // 00

    std::uint8_t unk0C[0xB4];  // 0C
    float        actorRadius;  // C0
};
static_assert(offsetof(BSPathingRequest, actorRadius) == 0xC0, "BSPathingRequest::actorRadius offset");

// What other agents tell about where the mover is going. Partial view.
class IMovementQueryDeltas : public IMovementInterface
{
public:
    virtual void Slot01();                                     // 01
    virtual void Slot02();                                     // 02
    virtual void Slot03();                                     // 03
    virtual void GetPredictedLocation(NiPoint3& a_location);   // 04
};

// A message that says the movement is blocked.
class MovementMessageBlocked : public MovementMessage
{
};

template <class T>
class BSTSingletonExplicit
{
public:
    static T* instance;  // data at 0x3350a00 for the movement manager
};

// The shared objects that the movement code works with. Partial view.
class MovementManager : public BSTSingletonExplicit<MovementManager>
{
public:
    std::uint8_t                            unk00[0x20];             // 00
    BSTSmartPointer<MovementMessageBlocked> movementBlockedMessage;  // 20
};

extern BSFixedString g_name3350af0;  // data at 0x3350af0

extern Setting g_bStaticAvoidanceTriggerMovementBlocked20d4408;  // data at 0x20d4408
extern Setting g_fAcceptableErrorRatio20d4468;                   // data at 0x20d4468
extern Setting g_fDefaultAvoidNodeCost20d4480;                   // data at 0x20d4480
extern Setting g_fDefaultStaticAvoidNodeRadius20d4498;           // data at 0x20d4498

// What the path manager calls on its agents.
class IMovementPathManagerAgent : public IPipelineStageInterface
{
public:
    virtual void Slot01();                                                                                           // 01
    virtual void Slot02();                                                                                           // 02
    virtual void Update(const MovementPathManagerUpdateData& a_data, MovementPathManagerAgentReturnData& a_result);  // 03
};

class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent
{
};

// Keeps a moving actor away from places where it got stuck. Partial view.
class MovementPathManagerAgentStaticAvoider :
    public MovementPathManagerAgent  // 00
{
public:
    void Update(const MovementPathManagerUpdateData& a_data, MovementPathManagerAgentReturnData& a_result) override;  // 03, compared: 0x121c9e0

    std::uint64_t                           unk20[3];                // 20
    IMovementControllerRegisterInterface*   registerInterface;       // 38
    Obj1250cd0                              progress;                // 40
    BSTSmallArray<BSPathingAvoidNode>       avoidNodes;              // 70
    BSTSmartPointer<BSPathingRequest>       request;                 // A8
    float                                   errorDistanceThreshold;  // B0
    float                                   errorTimeThreshold;      // B4
    std::uint32_t                           unkB8;                   // B8
};
static_assert(offsetof(MovementPathManagerAgentStaticAvoider, registerInterface) == 0x38, "registerInterface offset");
static_assert(offsetof(MovementPathManagerAgentStaticAvoider, request) == 0xA8, "request offset");
