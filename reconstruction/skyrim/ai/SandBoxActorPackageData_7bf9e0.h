// Source exposure: mixed (the executable's run-time type information; the pinned image listing; the public Fallout: New Vegas sibling decompilation; names of the public Fallout 4 sibling decompilation through merged headers; the public Fallout 3 and the anonymous Fallout 4 sibling through the included headers; CrashLogger PDB names and community declarations through the included shared headers).
// Code origin: original reconstruction from the pinned image listing; the function was named, and its steps checked, after the cited sibling body
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: LicenseRef-Author-Permission
// Adapted bodies: SandBoxActorPackageData::InitLoadGame, from the cited sibling. From the included headers, credited there: BSTArray::DestructItems (bscore/BSTArray_ce0a20.h), NiPointer::~NiPointer (gamebryo/nimain/NiPointer.h)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout/ai/sandboxpackage.cpp:263 (SandBoxActorPackageData::InitLoadGame, CC0-1.0)
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:447 (BSTArray::DestructItems, through bscore/BSTArray_ce0a20.h)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsmenu/debugtext_ob1_variant.cpp:1535 (NiPointer::~NiPointer, through gamebryo/nimain/NiPointer.h; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp:2513 (NiPointer::~NiPointer, through gamebryo/nimain/NiPointer.h; CC0-1.0)
// The body of BSTArray::DestructItems: SIBLING(fo4-private@1b765c70, author-permission)
// The body of NiPointer::~NiPointer: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// The body of NiPointer::~NiPointer: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0)
// The adapted body of InitLoadGame: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// SandBoxActorPackageData: EXE_RTTI STANDIN; the function is slot 7 of the table of this class; declared again because the merged headers of the class declare other slots as the function they compare
// ActorPackageData, ActorPackageLoadFormBuffer: from skyrim/ai/ActorPackageData_178f70.h, labelled there; InitLoadGame overrides the slot of that name
// TESObjectREFR, ExtraDataList, BaseExtraList, BaseExtraList::data, presence, _extraData, _lock, extraList, objectReference, angle, location, OBJ_REFR, TESObjectREFR::data, parentCell, loadedData: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN; declared again because no merged header of TESObjectREFR has Function2ff6d0 beside Function2e4920, and no ExtraDataList with these members has the two functions called here
// BSExtraData, PresenceBitfield, BGSKeyword, LOADED_REF_DATA, TESBoundObject, TESObjectCELL, BSAnimationGraphEvent: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); only named
// ExtraDataList::GetLinkedRef: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); as in the merged skyrim_shared/extradata/ExtraDataList_167450.h
// PatrolRefData, idleTime: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim/ai/BGSProcedureSandbox_47d660.h
// SetMarkerReserved, aiMarkerIndex, apActor, abVal, abAllowOverwriting: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim_shared/refs/TESObjectREFR_2ff520.cpp
// SANDBOX_PROCEDURE, bFood, bChair, bBed: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0); as in the merged skyrim/ai/SandBoxActorPackageData_7bed40.h
// kEat, SandBoxEntry, target, procedure, baseScore, cachedScore, potentialTargets: GUESS(low); as in the merged skyrim/ai/SandBoxActorPackageData_7bed40.h
// kUnk04: GUESS(low); the value 4, whose meaning is not known
// Function2e4920, Function2ff6d0, Function16d980, g_counterValue3275610: GUESS(low); the names of the merged units of these callees and of bsmain/Main_6595c0.h
// unk08, unk0C, unk10, handle14, unk18, unk1C, unk20, unk40, unk44, unk48, handle4C, unk50, handle54, unk58, unk5C, unk60, unk64, unk68, unk6C: GUESS(low); after the names of the merged skyrim/ai/SandBoxActorPackageData_7bf320.h
// unk90, a_buffer, a_flag, a_keyword: GUESS(low)
// BSTArray, BSTArrayHeapAllocator, ObjectRefHandle, ObjectRefPtr, ReadAt, RemoveUnordered, BSHandleRefObject, TESForm, BSTEventSink, IAnimationGraphManagerHolder, NiPoint3, BSReadWriteLock: from the included headers, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../bscore/BSReadWriteLock.h"
#include "../../bscore/BSTEventSink.h"
#include "../../gamebryo/nianimation/IAnimationGraphManagerHolder_194880.h"
#include "../../gamebryo/nimain/NiPoint3_f23b90.h"
#include "../../skyrim_shared/forms/TESForm.h"
#include "ActorPackageData_178f70.h"
#include "BSPointerHandleManagerInterface.h"

class Actor;
class BGSKeyword;
class BSExtraData;
class TESBoundObject;
class TESObjectCELL;
struct LOADED_REF_DATA;
struct PresenceBitfield;

extern std::uint32_t g_counterValue3275610;  // data at 0x3275610, the clock of the game in milliseconds

// What a place on a patrol keeps.
struct PatrolRefData
{
    float idleTime;  // 00
};

// The records of a list and the bits that say which kinds it has.
class BaseExtraList
{
public:
    virtual ~BaseExtraList();  // 00

    BSExtraData*      data;      // 08
    PresenceBitfield* presence;  // 10
};
static_assert(sizeof(BaseExtraList) == 0x18, "BaseExtraList size");

// The extra data of a reference.
class ExtraDataList
{
public:
    TESObjectREFR* GetLinkedRef(const BGSKeyword* a_keyword) const;  // callee at 0x167450
    PatrolRefData* Function16d980();                                 // callee at 0x16d980

    BaseExtraList           _extraData;  // 00
    mutable BSReadWriteLock _lock;       // 18
};
static_assert(sizeof(ExtraDataList) == 0x20, "ExtraDataList size");

// What a reference places in the world, its angle and its place.
struct OBJ_REFR
{
    TESBoundObject* objectReference;  // 00
    NiPoint3        angle;            // 08
    NiPoint3        location;         // 14
};
static_assert(sizeof(OBJ_REFR) == 0x20, "OBJ_REFR size");

// A placed object. Partial view: its own virtual functions are left out.
class TESObjectREFR :
    public TESForm,                              // 00
    public BSHandleRefObject,                    // 20
    public BSTEventSink<BSAnimationGraphEvent>,  // 30
    public IAnimationGraphManagerHolder          // 38
{
public:
    void Function2e4920(bool a_flag);  // callee at 0x2e4920
    bool Function2ff6d0(bool a_flag);  // callee at 0x2ff6d0
    bool SetMarkerReserved(std::uint32_t aiMarkerIndex, Actor* apActor, bool abVal, bool abAllowOverwriting);  // callee at 0x2ff520

    OBJ_REFR         data;        // 40
    TESObjectCELL*   parentCell;  // 60
    LOADED_REF_DATA* loadedData;  // 68
    ExtraDataList    extraList;   // 70
    std::uint64_t    unk90[2];    // 90
};
static_assert(offsetof(TESObjectREFR, data) == 0x40, "TESObjectREFR::data offset");
static_assert(offsetof(TESObjectREFR, extraList) == 0x70, "TESObjectREFR::extraList offset");
static_assert(sizeof(TESObjectREFR) == 0xA0, "TESObjectREFR size");

// What an actor may do in a sandbox package; only the values that are used here.
enum class SANDBOX_PROCEDURE : std::int32_t
{
    kEat = 2,
    kUnk04 = 4
};

// Something an actor may use, and how.
struct SandBoxEntry
{
    ObjectRefHandle   target;       // 00
    SANDBOX_PROCEDURE procedure;    // 04
    std::int32_t      baseScore;    // 08
    std::int32_t      cachedScore;  // 0C
};
static_assert(sizeof(SandBoxEntry) == 0x10, "SandBoxEntry size");

// What an actor running a sandbox package keeps.
class SandBoxActorPackageData : public ActorPackageData
{
public:
    void InitLoadGame(ActorPackageLoadFormBuffer* a_buffer) override;  // 07, compared: 0x7bf9e0

    std::uint32_t                                  unk08;             // 08
    std::int32_t                                   unk0C;             // 0C
    std::uint32_t                                  unk10;             // 10
    ObjectRefHandle                                handle14;          // 14
    std::uint32_t                                  unk18;             // 18
    std::uint32_t                                  unk1C;             // 1C
    std::uint32_t                                  unk20;             // 20
    BSTArray<SandBoxEntry, BSTArrayHeapAllocator>  potentialTargets;  // 28
    std::uint32_t                                  unk40;             // 40
    std::uint8_t                                   unk44;             // 44
    bool                                           bFood;             // 45
    bool                                           bChair;            // 46
    bool                                           bBed;              // 47
    std::uint32_t                                  unk48;             // 48
    ObjectRefHandle                                handle4C;          // 4C
    std::uint8_t                                   unk50;             // 50
    ObjectRefHandle                                handle54;          // 54
    std::uint32_t                                  unk58;             // 58
    std::uint32_t                                  unk5C;             // 5C
    std::uint32_t                                  unk60;             // 60
    std::uint32_t                                  unk64;             // 64
    std::int32_t                                   unk68;             // 68
    std::uint8_t                                   unk6C[7];          // 6C
};
static_assert(offsetof(SandBoxActorPackageData, handle14) == 0x14, "SandBoxActorPackageData::handle14 offset");
static_assert(offsetof(SandBoxActorPackageData, potentialTargets) == 0x28, "SandBoxActorPackageData::potentialTargets offset");
static_assert(offsetof(SandBoxActorPackageData, bBed) == 0x47, "SandBoxActorPackageData::bBed offset");
static_assert(offsetof(SandBoxActorPackageData, handle4C) == 0x4C, "SandBoxActorPackageData::handle4C offset");
static_assert(offsetof(SandBoxActorPackageData, handle54) == 0x54, "SandBoxActorPackageData::handle54 offset");
static_assert(offsetof(SandBoxActorPackageData, unk6C) == 0x6C, "SandBoxActorPackageData::unk6C offset");
static_assert(sizeof(SandBoxActorPackageData) == 0x78, "the size its deleting destructor frees");
