// Source exposure: mixed (the pinned image listing and its run-time type information; the public sibling decompilation, community declarations and CrashLogger PDB names, through merged units; the sources of the included headers).
// Code origin: reconstructed from the pinned image listing with adapted bodies as listed under Adapted bodies.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141bf0000_a_f2.cpp:8 (NiPoint3::operator- and Dot, by way of the merged gamebryo/nimain/NiPoint3_f274e0.h; the file itself was not opened; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140e5bbe0.cpp:471 (BSTSmartPointer::reset, by way of the merged bscore/BSTSmartPointer_739a40.h; the file itself was not opened; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1424d0000_f_f5_mbstarrayheap-bstarray-nipoint3ops-nipoint3.cpp:172 resembles GetSquaredDistance (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1406dbfd0.cpp:249 resembles BSPathingLocation::SetClientData (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1411eeac0.cpp:67 resembles BSPathingGoal::SetGoalRadius (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140020000_8_f4_mbstarray-nipoint3copy-nipoint3.cpp:104 resembles BSPathingAvoidNodeArray::BSPathingAvoidNodeArray (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Adapted bodies: BSPathingLocation::GetClientData and SetClientData and BSPathingGoal::SetGoalKind as in the merged skyrim/ai/BGSProcedurePatrol_47a880.h; GetSquaredDistance follows the merged skyrim/ai/combat/CombatTargetLocationSearch_858f30.h; BSTArray::Begin, End, Remove and Clear run from bscore/BSTArray_ce0a20.h, BSTSmartPointer from bscore/BSTSmartPointer_739a40.h, NiPointer from gamebryo/nimain/NiPointer_2df840.h, NiPoint3 from gamebryo/nimain/NiPoint3_f274e0.h and BSPointerHandle from skyrim_shared/refs/BSPointerHandle_4792c0.h, each credited there (CC0-1.0, MIT)
// CombatPathingGoalPolicyFindTargetLocation, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicyLocation, CombatNavmeshSearch, CombatPathingRequest, PathingRequest, BSPathingRequest, CombatPathBuilder, BSFastNavmeshTriLocation: EXE_RTTI STANDIN; partial views
// CombatTargetLocationSearch, CombatObject: EXE_RTTI STANDIN; the first is a partial view
// CombatPathingGoalPolicyFindTargetLocation::Init, CombatPathingGoalPolicyStandard::Init: GUESS(low); as in the merged CombatPathingGoalPolicyStandard.h and CombatNavmeshSearchT.h, whose constructor calls it
// CombatPathingGoalPolicyFindTargetLocation::search, CombatPathingGoalPolicyLocation::location, targetLocationSearch: GUESS(low)
// BSPathingLocation, BSPathingStart, BSPathingGoal, BSPathingRestrictions, BSPathingSearchParameters, BSPathingActorAttributes, BSPathingLocation::location, navMeshInfo, navMeshInfoArray, pathingCell, triangle, clientData: CRASHLOGGER_PDB(59818@2026.10.24)
// BSPathingLocation::flags, BSPathingStart::location, BSPathingStart::tangent, targetPoint, targetAngleTolerance, BSPathingGoal::location, zDelta, goalRadius, normalizeSpeedAtGoal, avoidNodeArray: CRASHLOGGER_PDB(59818@2026.10.24)
// BSPathingActorAttributes::radius, height, lockData, BSPathingActorAttributes::data, start, goal, restrictions, actorAttributes, BSPathingLockData: CRASHLOGGER_PDB(59818@2026.10.24)
// searchParameters, preferredCostFactor, tangentSmoothingFactor, retryCount, BSPathingSearchParameters::flags: COMMUNITY(powerof3/CommonLibSSE@654e55f, GPL-3.0)
// areaCenter, areaRadius: CRASHLOGGER_PDB(59818@2026.10.24); as in the merged skyrim/ai/movement/MovementPlannerAgentWarp_7a9f20.h
// CombatPathingRequest::actor, GetClientData, SetClientData: GUESS(low); as in the merged CombatPath_8da190.h
// SetPointToFace: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim/ai/AIProcess_7146e0.h
// SetGoalKind, kGoalKindPoint: GUESS(low); as in the merged skyrim/ai/BGSProcedurePatrol_47a880.h
// kGoalKindUnk1, kGoalKindMask, kFacingMask, ClearFacing, SetGoalRadius, kAvoidCost, IsAtLeast, IsBeyond: GUESS(low)
// BSPathingAvoidNode, AVOID_NODE_TYPE, Point1, Point2, fRadius, fCost, eType: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim/ai/movement/MovementPlannerAgentWarp_7a9f20.h
// BSPathingAvoidNodeArray: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim/ai/SpectatorPackage_7c1aa0.h
// kOnePlace: GUESS(low); as in the merged skyrim/ai/SpectatorPackage_7c1aa0.h
// CombatTargetLocationData, uiTriangleKey, TargetLocation, Location, CombatTargetLocationSearchResult, pTargetLocationSearchResult, GoalTriangleKeyArray, GoalLocationArray: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// hActor, hTarget, uiTargetID, fDistance, fActorSize, eState, STATE, kSearching, BSFastNavmeshTriHandle, pNavMesh, usTriangle: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// GetSquaredDistance, CombatTargetLocationSearch::kFailed, Reset, Function859230, CombatPathResult, unkA9, refCount: GUESS(low)
// State, kFound, CombatNavmeshSearch::State::kFailed, currentNode, startNode, bestNode, builder, request, result: GUESS(low); as in the merged CombatNavmeshSearchT.h
// CombatNavmeshSearch::state: CRASHLOGGER_PDB(59818@2026.10.24); as in the merged CombatNavmeshSearchT.h
// GetObjectType, SaveGame, LoadGame: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// CombatManager: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN
// SampleQuery85fa50::actor, SampleQuery85fa50::position, samples: GUESS(low)
// SampleQuery85fa50, SampleMap_85fa50, Function85fa50, out: GUESS(low) STANDIN; as in the merged unmapped/support/SampleMap_85fa50.h, which holds the actor as a number and the offset as three numbers
// Pathing: EXE_RTTI STANDIN; partial view
// Function4dab30: GUESS(low); as in the merged skyrim_shared/pathfinding/Pathing_4dab30.cpp
// fCombatTargetLocationMaxDistance, fCombatTargetLocationPathingRadius, fCombatTargetLocationAvoidNodeRadiusOffset, fCombatAngleTolerance: OBSERVED; the name that each setting holds in the image
// g_pathing31df208, g_combatManager3254a78, g_radiansPerDegree18121c8: GUESS(low)
// a_from, a_to, a_radius, a_data, a_kind, a_point, a_tolerance, a_arg3, a_size, a_buffer, a_search, a_actor, a_position, a_out, a_key, a_query, a_first, a_second, difference, unkNN: GUESS(low)
// BSNavmesh, BSNavmeshInfo, BSPathingCell, BGSSaveGameBuffer, BGSLoadGameBuffer: EXE_RTTI; declared only
// The merged CombatPathingGoalPolicyStandard.h cannot be included: the headers it needs declare arrays and smart pointers of their own beside those of bscore/.
#pragma once

#include <cfloat>
#include <cstddef>
#include <cstdint>

#include "bscore/BSTArray_ce0a20.h"
#include "bscore/BSTSmartPointer_739a40.h"
#include "bsmain/SettingT.h"
#include "gamebryo/nimain/NiPoint3_f274e0.h"
#include "skyrim_shared/refs/BSPointerHandle_4792c0.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSNavmesh;
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLockData;
class CombatNavmeshSearch;
class CombatTargetLocationSearchResult;
class GameSettingCollection;

// What a path through a place to avoid costs.
constexpr float kAvoidCost = 1.0f;

// The square of the distance between two points.
inline float GetSquaredDistance(const NiPoint3& a_from, const NiPoint3& a_to)
{
    const NiPoint3 difference = a_from - a_to;
    return difference.Dot(difference);
}

// Whether two points are a radius or more apart.
inline bool IsAtLeast(const NiPoint3& a_from, const NiPoint3& a_to, float a_radius)
{
    return GetSquaredDistance(a_from, a_to) >= a_radius * a_radius;
}

// Whether two points are further apart than a radius.
inline bool IsBeyond(const NiPoint3& a_from, const NiPoint3& a_to, float a_radius)
{
    return GetSquaredDistance(a_from, a_to) > a_radius * a_radius;
}

// A place in the world and, once worked out, the navmesh triangle it lies on.
class BSPathingLocation
{
public:
    // The byte the request's owner keeps with the place.
    std::uint8_t GetClientData() const { return clientData; }
    void         SetClientData(std::uint8_t a_data) { clientData = a_data; }

    NiPoint3                  location;          // 00
    std::uint32_t             unk0C;             // 0C
    BSNavmeshInfo*            navMeshInfo;       // 10
    void*                     navMeshInfoArray;  // 18
    BSPathingCell*            pathingCell;       // 20
    std::uint16_t             triangle;          // 28
    std::uint8_t              flags;             // 2A
    std::uint8_t              clientData;        // 2B
    std::uint32_t             unk2C;             // 2C
};
static_assert(sizeof(BSPathingLocation) == 0x30, "BSPathingLocation size");

// Where a path should end.
struct BSPathingGoal
{
    static constexpr std::uint8_t kGoalKindUnk1 = 1;
    static constexpr std::uint8_t kGoalKindPoint = 2;
    static constexpr std::uint8_t kGoalKindMask = 0x3;
    static constexpr std::uint8_t kFacingMask = 0xC;

    // Says how the target point is meant.
    void SetGoalKind(std::uint8_t a_kind) { location.SetClientData((location.GetClientData() & ~kGoalKindMask) | a_kind); }

    // Asks for no facing at the end.
    void ClearFacing() { location.SetClientData(location.GetClientData() & ~kFacingMask); }

    // How near the path has to come; a radius that is not positive means any distance.
    void SetGoalRadius(float a_radius) { goalRadius = a_radius > 0.0f ? a_radius : FLT_MAX; }

    void SetPointToFace(const NiPoint3& a_point, float a_tolerance, bool a_arg3);  // callee at 0x11cb430

    NiPoint3          targetPoint;           // 00
    float             targetAngleTolerance;  // 0C
    BSPathingLocation location;              // 10
    float             zDelta;                // 40
    float             goalRadius;            // 44
    float             normalizeSpeedAtGoal;  // 48
    std::uint32_t     unk4C;                 // 4C
};
static_assert(sizeof(BSPathingGoal) == 0x50, "BSPathingGoal size");

// Where a path begins.
struct BSPathingStart
{
    BSPathingLocation location;  // 00
    float             tangent;   // 30
    std::uint32_t     unk34;     // 34
};
static_assert(sizeof(BSPathingStart) == 0x38, "BSPathingStart size");

// A place, or a line between two places, that a path should keep away from.
class BSPathingAvoidNode
{
public:
    // What shape the place has.
    enum class AVOID_NODE_TYPE : std::uint32_t
    {
        kOnePlace = 0
    };

    NiPoint3        Point1;   // 00
    NiPoint3        Point2;   // 0C
    float           fRadius;  // 18
    float           fCost;    // 1C
    AVOID_NODE_TYPE eType;    // 20
};
static_assert(sizeof(BSPathingAvoidNode) == 0x24, "BSPathingAvoidNode size");

// noinline: the target calls the append at 0x860c80 out of line; it is compiled in unmapped/support/RecordArray860c80_860c80.cpp.
extern template std::uint32_t BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add(const BSPathingAvoidNode&);

// The places one request keeps away from. Several requests can share it.
class BSPathingAvoidNodeArray : public BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>, public BSIntrusiveRefCounted
{
public:
    // Starts empty and without a holder; the counter class sets no start value of its own.
    BSPathingAvoidNodeArray() { _refCount = 0; }
    ~BSPathingAvoidNodeArray();  // callee at 0x46cf60

    static void* operator new(std::size_t a_size);  // callee at 0x10b9f0
};
static_assert(sizeof(BSPathingAvoidNodeArray) == 0x20, "BSPathingAvoidNodeArray size");

// What a path has to keep away from and the area it has to stay in.
struct BSPathingRestrictions
{
    BSTSmartPointer<BSPathingAvoidNodeArray> avoidNodeArray;  // 00
    NiPoint3                                 areaCenter;      // 08
    float                                    areaRadius;      // 14
};
static_assert(sizeof(BSPathingRestrictions) == 0x18, "BSPathingRestrictions size");

// How the search weighs its steps, and a word of flags.
struct BSPathingSearchParameters
{
    float         preferredCostFactor;     // 00
    float         tangentSmoothingFactor;  // 04
    std::uint16_t retryCount;              // 08
    std::uint16_t flags;                   // 0A
};
static_assert(sizeof(BSPathingSearchParameters) == 0xC, "BSPathingSearchParameters size");

// The size of the mover and a word of flags.
struct BSPathingActorAttributes
{
    float              radius;    // 00
    float              height;    // 04
    BSPathingLockData* lockData;  // 08; a counted pointer, not used here
    std::uint32_t      data;      // 10
};
static_assert(sizeof(BSPathingActorAttributes) == 0x18, "BSPathingActorAttributes size");

// What a path search is asked for. Partial view: the slots after the first are left out.
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();  // 00

    BSPathingStart            start;             // 010
    BSPathingGoal             goal;              // 048
    BSPathingRestrictions     restrictions;      // 098
    BSPathingSearchParameters searchParameters;  // 0B0
    BSPathingActorAttributes  actorAttributes;   // 0C0
    std::uint64_t             unk0D8[5];         // 0D8
};
static_assert(offsetof(BSPathingRequest, goal) == 0x48, "BSPathingRequest::goal offset");
static_assert(offsetof(BSPathingRequest, actorAttributes) == 0xC0, "BSPathingRequest::actorAttributes offset");
static_assert(sizeof(BSPathingRequest) == 0x100, "BSPathingRequest size");

// The engine's request; only its place between the two others matters here.
class PathingRequest : public BSPathingRequest
{
};

// The request a fighting actor makes: the plain request and the actor it is for. Partial view: the members after the actor are left out.
class CombatPathingRequest : public PathingRequest
{
public:
    ActorHandle actor;  // 100
};
static_assert(offsetof(CombatPathingRequest, actor) == 0x100, "CombatPathingRequest::actor offset");

// What a search has found so far. Partial view.
class CombatPathResult
{
public:
    std::uint32_t refCount;     // 00
    std::uint8_t  unk04[0xA5];  // 04
    bool          unkA9;        // A9
};
static_assert(offsetof(CombatPathResult, unkA9) == 0xA9, "CombatPathResult::unkA9 offset");

// Builds the path a request asks for. Partial view: the slots after the first and the members after the result are left out.
class CombatPathBuilder
{
public:
    virtual ~CombatPathBuilder();  // 00

    CombatPathingRequest* request;  // 08
    CombatPathResult*     result;   // 10
};

// A triangle of a loaded navmesh.
struct BSFastNavmeshTriHandle
{
    BSNavmesh*    pNavMesh;    // 00
    std::uint16_t usTriangle;  // 08
};
static_assert(sizeof(BSFastNavmeshTriHandle) == 0x10, "BSFastNavmeshTriHandle size");

// A triangle and the point on it that the search measures from.
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // 10
};
static_assert(sizeof(BSFastNavmeshTriLocation) == 0x20, "BSFastNavmeshTriLocation size");

// Searches the navigation meshes for a combat path. Partial view: the slots after the first are left out.
class CombatNavmeshSearch
{
public:
    enum class State
    {
        kFound = 1,
        kFailed = 2
    };

    virtual ~CombatNavmeshSearch();  // 00

    std::uint8_t          unk008[0x118];  // 008
    void*                 currentNode;    // 120
    void*                 startNode;      // 128
    std::uint8_t          unk130[0x30];   // 130
    CombatPathBuilder*    builder;        // 160
    CombatPathingRequest* request;        // 168
    std::uint8_t          unk170[0x60];   // 170
    void*                 bestNode;       // 1D0
    std::uint64_t         unk1D8;         // 1D8
    State                 state;          // 1E0
};
static_assert(offsetof(CombatNavmeshSearch, builder) == 0x160, "CombatNavmeshSearch::builder offset");
static_assert(sizeof(CombatNavmeshSearch) == 0x1E8, "CombatNavmeshSearch size");

// The base of the combat AI's objects.
class CombatObject : public NiRefObject
{
public:
    virtual unsigned GetObjectType() = 0;                    // 02
    virtual void     SaveGame(BGSSaveGameBuffer* a_buffer);  // 03
    virtual void     LoadGame(BGSLoadGameBuffer* a_buffer);  // 04
};
static_assert(sizeof(CombatObject) == 0x10, "CombatObject size");

// A place to fight a target from, and the triangle of the navmesh that it lies on.
struct CombatTargetLocationData
{
    std::uint32_t uiTriangleKey;   // 00
    NiPoint3      TargetLocation;  // 04
    float         fRadius;         // 10
    NiPoint3      Location;        // 14
};
static_assert(sizeof(CombatTargetLocationData) == 0x20, "CombatTargetLocationData size");

// Looks for a free place to fight a target from. Partial view: the members after the state are left out.
class CombatTargetLocationSearch : public CombatObject
{
public:
    enum STATE : std::uint32_t
    {
        kSearching = 0,  // no place is reserved yet
        kFailed = 2      // guess: the path search fails with it
    };

    // Forgets the places of an earlier search.
    void Reset()
    {
        GoalTriangleKeyArray.Clear();
        GoalLocationArray.Clear();
        eState = kSearching;
    }

    bool Function859230(CombatNavmeshSearch* a_search);  // callee at 0x859230

    CombatTargetLocationSearchResult*                         pTargetLocationSearchResult;  // 10
    BSTArray<std::uint32_t, BSTArrayHeapAllocator>            GoalTriangleKeyArray;         // 18
    BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator> GoalLocationArray;            // 30
    std::uint32_t                                             hActor;                       // 48
    std::uint32_t                                             hTarget;                      // 4C
    std::uint32_t                                             uiTargetID;                   // 50
    NiPoint3                                                  TargetLocation;               // 54
    float                                                     fDistance;                    // 60
    float                                                     fActorSize;                   // 64
    STATE                                                     eState;                       // 68
};
static_assert(offsetof(CombatTargetLocationSearch, GoalLocationArray) == 0x30, "GoalLocationArray offset");
static_assert(offsetof(CombatTargetLocationSearch, eState) == 0x68, "eState offset");

// What the samples are asked for: the actor to leave out, an offset, and where the answers go.
struct SampleQuery85fa50
{
    SampleQuery85fa50(ActorHandle a_actor, const NiPoint3& a_position, BSPathingAvoidNodeArray* a_out) :
        actor(a_actor), position(a_position), out(a_out)
    {
    }

    ActorHandle                                          actor;     // 00
    NiPoint3                                             position;  // 04
    BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>* out;       // 10
};
static_assert(offsetof(SampleQuery85fa50, out) == 0x10, "SampleQuery85fa50::out offset");

// The samples by the number of their target; the merged unmapped/support/SampleMap_85fa50.h has its members.
class SampleMap_85fa50
{
public:
    void Function85fa50(std::uint32_t a_key, SampleQuery85fa50* a_query);  // callee at 0x85fa50
};

// Partial view: the members after the samples are left out.
class CombatManager
{
public:
    std::uint64_t     unk00[7];  // 00
    SampleMap_85fa50* samples;   // 38
};
static_assert(offsetof(CombatManager, samples) == 0x38, "CombatManager::samples offset");

// The game's path search. Partial view.
class Pathing
{
public:
    bool Function4dab30(BSPathingLocation& a_first, BSPathingLocation& a_second);  // callee at 0x4dab30
};

// Goes to one location.
class CombatPathingGoalPolicyLocation
{
public:
    BSFastNavmeshTriLocation location;  // 00
};

// The same as its base, but for what it does when a search begins.
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation
{
public:
    void Init(CombatNavmeshSearch* a_search);  // callee at 0x8e3eb0
};
static_assert(sizeof(CombatPathingGoalPolicyStandard) == 0x20, "CombatPathingGoalPolicyStandard size");

// Goes to a place near the target.
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard
{
public:
    void Init(CombatNavmeshSearch* a_search);  // compared: 0x85cce0

    NiPointer<CombatTargetLocationSearch> targetLocationSearch;  // 20
    CombatNavmeshSearch*                  search;                // 28
};
static_assert(sizeof(CombatPathingGoalPolicyFindTargetLocation) == 0x30, "CombatPathingGoalPolicyFindTargetLocation size");

extern Pathing*       g_pathing31df208;           // data at 0x31df208
extern CombatManager* g_combatManager3254a78;     // data at 0x3254a78
extern const float    g_radiansPerDegree18121c8;  // data at 0x18121c8

extern SettingT<GameSettingCollection> fCombatTargetLocationMaxDistance;            // data at 0x20a2420
extern SettingT<GameSettingCollection> fCombatTargetLocationPathingRadius;          // data at 0x20a2450
extern SettingT<GameSettingCollection> fCombatTargetLocationAvoidNodeRadiusOffset;  // data at 0x20a2480
extern SettingT<GameSettingCollection> fCombatAngleTolerance;                       // data at 0x20a0e78
