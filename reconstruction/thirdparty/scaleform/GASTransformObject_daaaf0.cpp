// Source exposure: mixed (the pinned image listing; CrashLogger PDB names; CommonLibSSE-NG declarations and adapted body through the included headers).
// Code origin: original reconstruction from the pinned image listing, with the adapted body listed below; no Scaleform SDK source was used.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-gs-noeh.json
// 0xdaaaf0 GASTransformObject::GetMemberRaw
// CI hash: 0xdaaaf0 ?GetMemberRaw@GASTransformObject@@UEAA_NPEAVGASEnvironment@@AEBVASConstString@@PEAVGASValue@@@Z
// Adapted bodies, MIT and treated as adapted: CollectedPtr::~CollectedPtr, shaped like CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/G/GPtr.h:77.
// RoundToPixels, a_twips, kTwipsPerPixel: GUESS(low)
#include "GASTransformObject_daaaf0.h"

#include <cstring>

// A length in twips as whole pixels, rounded.
static inline double RoundToPixels(float a_twips)
{
    constexpr float kTwipsPerPixel = 20.0f;
    return static_cast<std::int32_t>(a_twips / kTwipsPerPixel + 0.5f);
}

// Gives the parts of the transform of the character to a script; any other name is an ordinary member.
bool GASTransformObject::GetMemberRaw(GASEnvironment* a_env, const ASConstString& a_name, GASValue* a_value)
{
    const char* const name = a_name.GetText();
    // literal: OBSERVED; comparison selected by length
    if (std::strcmp(name, "pixelBounds") == 0) {
        bool found = true;
        CollectedPtr<GFxASCharacter> character;
        character.Share(ResolveTarget());
        if (character.get()) {
            const GRectF bounds = character.get()->GetBounds(character.get()->matrix);
            RectNumbers numbers;
            const double top = RoundToPixels(bounds.top);
            numbers.left = RoundToPixels(bounds.left);
            numbers.top = top;
            numbers.right = numbers.left + RoundToPixels(bounds.right - bounds.left);
            numbers.bottom = top + RoundToPixels(bounds.bottom - bounds.top);
            pixelBounds.get()->SetNumbers_da9780(a_env, numbers);
            a_value->SetAsObject_d0d6d0(pixelBounds.get());
        } else {
            a_value->SetUndefined();
            found = false;
        }
        return found;
    }
    // literal: OBSERVED; comparison selected by length
    if (std::strcmp(name, "colorTransform") == 0) {
        bool found = true;
        CollectedPtr<GFxASCharacter> character;
        character.Share(ResolveTarget());
        if (character.get()) {
            colorTransform.get()->colorTransform = character.get()->colorTransform;
            a_value->SetAsObject_d0d6d0(colorTransform.get());
        } else {
            a_value->SetUndefined();
            found = false;
        }
        return found;
    }
    // literal: OBSERVED; compared inline
    if (std::strcmp(name, "matrix") == 0) {
        bool found = true;
        CollectedPtr<GFxASCharacter> character;
        character.Share(ResolveTarget());
        if (character.get()) {
            const CharacterMatrixdaaaf0 characterMatrix = character.get()->matrix;
            SetMatrixTwips(matrix.get(), &a_env->stringContext, characterMatrix);
            a_value->SetAsObject_d0d6d0(matrix.get());
        } else {
            a_value->SetUndefined();
            found = false;
        }
        return found;
    }
    // literal: OBSERVED; comparison selected by length
    if (std::strcmp(name, "concatenatedColorTransform") == 0) {
        Cxformd6dcf0 concatenated;
        ConcatenateColorTransforms(concatenated);
        const CollectedPtr<ColorTransformObject_da3e50> object(new (a_env->stringContext.globalContext->heap) ColorTransformObject_da3e50(a_env));
        object.get()->colorTransform = concatenated;
        *a_value = GASValue(object.get());
        return true;
    }
    // literal: OBSERVED; comparison selected by length
    if (std::strcmp(name, "concatenatedMatrix") == 0) {
        CharacterMatrixdaaaf0 concatenated;
        ConcatenateMatrices(concatenated);
        const CollectedPtr<GASMatrixObject> object(new (a_env->stringContext.globalContext->heap) GASMatrixObject(a_env));
        SetMatrixTwips(object.get(), &a_env->stringContext, concatenated);
        *a_value = GASValue(object.get());
        return true;
    }
    return GASObject::GetMemberRaw(a_env, a_name, a_value);
}
