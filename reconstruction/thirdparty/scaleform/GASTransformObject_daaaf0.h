// Source exposure: mixed (the pinned image listing; CrashLogger PDB names; CommonLibSSE-NG declarations and adapted body through the included headers).
// Code origin: original reconstruction from the pinned image listing, with the adapted body listed below; no Scaleform SDK source was used.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// GASTransformObject, GASTransformObject::GetMemberRaw: STANDIN GUESS(low); slot 0x04 of the script interface
// GetSpecialTransformProperty, the name of the function there: CRASHLOGGER_PDB(59818@2026.10.24); not used, the slot has the name of the base
// GASTransformObject::ResolveTarget, GASTransformObject::ConcatenateColorTransforms, GASTransformObject::ConcatenateMatrices: GUESS(low)
// GASTransformObject::movieRoot, GASTransformObject::target, GASTransformObject::matrix, GASTransformObject::colorTransform, GASTransformObject::pixelBounds: GUESS(low)
// CharacterMatrixdaaaf0, CharacterMatrixdaaaf0::CharacterMatrixdaaaf0, CharacterMatrixdaaaf0::Prepend: GUESS(low) STANDIN
// GFxASCharacter, GFxASCharacter::colorTransform, GFxASCharacter::matrix: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// GFxASCharacter::GetBounds, GFxASCharacter::AddRef, GFxASCharacter::refCount, GFxASCharacter::parent: GUESS(low) STANDIN
// GFxCharacterHandle: STANDIN CRASHLOGGER_PDB(59818@2026.10.24)
// GFxMovieRoot: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); only named here
// ResolveCharacter, Release: CRASHLOGGER_PDB(59818@2026.10.24); there GFxValue::ObjectInterface::ResolveCharacter and GRefCountNTSImpl::Release
// GFxCharacterHandle::ResolveCharacter, GFxASCharacter::Release: GUESS(low) STANDIN; the classes that have them here
// Concatenate_d6e3e0, ColorTransformObject_da3e50: from unmapped/support/FreeFunction_da3e50.h; labelled there
// Adapted bodies, MIT and treated as adapted: CollectedPtr::~CollectedPtr, shaped like CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/G/GPtr.h:77.
#pragma once

#include "GASMatrixProto_da0ea0.h"
#include "GASRectangleProto_da5ec0.h"
#include "../../unmapped/support/FreeFunction_da3b80.h"
#include "../../unmapped/support/FreeFunction_da3e50.h"
#include "GRectF.h"

#include <cstddef>

// A character matrix as the script Matrix object takes it.
class CharacterMatrixdaaaf0 : public MatrixDa38b0
{
public:
    CharacterMatrixdaaaf0();                                // callee at 0xd03aa0
    // Copies the values one by one.
    CharacterMatrixdaaaf0(const CharacterMatrixdaaaf0& a_other)
    {
        xx = a_other.xx;
        xy = a_other.xy;
        tx = a_other.tx;
        yx = a_other.yx;
        yy = a_other.yy;
        ty = a_other.ty;
    }

    CharacterMatrixdaaaf0& Prepend(const CharacterMatrixdaaaf0& a_first);  // callee at 0xd039e0
};

// A character on the display list. Partial view.
class GFxASCharacter
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual GRectF GetBounds(const CharacterMatrixdaaaf0& a_matrix) const;  // 0D

    // Counts one more owner; the count is not thread-safe.
    void AddRef() { ++refCount; }
    void Release();  // callee at 0xcf3270

    // volatile: the merged GRefCountImplCore.h declares this count volatile, after the community header
    volatile std::int32_t refCount;        // 08
    std::uint8_t          unk0C[0x24];     // 0C
    GFxASCharacter*       parent;          // 30
    Cxformd6dcf0          colorTransform;  // 38
    CharacterMatrixdaaaf0 matrix;          // 58
};
static_assert(offsetof(GFxASCharacter, parent) == 0x30, "parent offset");
static_assert(offsetof(GFxASCharacter, colorTransform) == 0x38, "colorTransform offset");
static_assert(offsetof(GFxASCharacter, matrix) == 0x58, "matrix offset");

class GFxMovieRoot;

// A link by name to a character that may be gone.
class GFxCharacterHandle
{
public:
    GFxASCharacter* ResolveCharacter(GFxMovieRoot* a_movieRoot);  // callee at 0xd37030
};

// The script Transform object of a character.
class GASTransformObject : public GASObject
{
public:
    bool GetMemberRaw(GASEnvironment* a_env, const ASConstString& a_name, GASValue* a_value) override;  // compared: 0xdaaaf0

    // The character that the object stands for, or none.
    GFxASCharacter* ResolveTarget() const { return movieRoot ? target->ResolveCharacter(movieRoot) : nullptr; }

    // Applies the color transforms of the character and of all its parents, nearest first.
    void ConcatenateColorTransforms(Cxformd6dcf0& a_result) const
    {
        CollectedPtr<GFxASCharacter> character;
        character.Share(ResolveTarget());
        if (character.get()) {
            GFxASCharacter* current = character.get();
            do {
                Concatenate_d6e3e0(&a_result, current->colorTransform);
                current = current->parent;
            } while (current);
        }
    }

    // The same for the matrices.
    void ConcatenateMatrices(CharacterMatrixdaaaf0& a_result) const
    {
        CollectedPtr<GFxASCharacter> character;
        character.Share(ResolveTarget());
        if (character.get()) {
            GFxASCharacter* current = character.get();
            do {
                a_result.Prepend(current->matrix);
                current = current->parent;
            } while (current);
        }
    }

    GFxMovieRoot*                              movieRoot;       // 68
    GFxCharacterHandle*                        target;          // 70
    CollectedPtr<GASMatrixObject>              matrix;          // 78
    CollectedPtr<ColorTransformObject_da3e50>  colorTransform;  // 80
    CollectedPtr<GASRectangleObject>           pixelBounds;     // 88
};
static_assert(offsetof(GASTransformObject, movieRoot) == 0x68, "movieRoot offset");
static_assert(offsetof(GASTransformObject, pixelBounds) == 0x88, "pixelBounds offset");
