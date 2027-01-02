// Source exposure: mixed (community headers; merged units; the pinned image listing).
// Code origin: original, written from the merged units of thirdparty/scaleform and checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-gs-noeh.json
// 0xd57620 GASMovieClipProto::globalToLocal
// Adapted bodies: none
#include "GASMovieClipProto_d57620.h"

// Converts twips, the unit of the display objects, to pixels, the unit of the scripts.
inline double TwipsToPixels(double a_twips)
{
    return a_twips / GASMovieClipProto::kTwipsPerPixel;
}

// Converts a point of the stage, in place, to the coordinates of a movie clip.
inline void StageToClip(const GFxSprite* a_sprite, GPointF* a_point)
{
    GMatrix2D worldMatrix;
    a_sprite->GetWorldMatrix(&worldMatrix);
    *a_point = worldMatrix.TransformByInverse(*a_point);
}

// The script function MovieClip.globalToLocal: converts the point object in the argument, in place, from the coordinates of the stage to those of the movie clip.
// The object stays as it is when its x or y is not a number.
void GASMovieClipProto::globalToLocal(const GASFnCall& a_call)
{
    a_call.result->SetUndefined();
    GFxSprite* sprite = GFxSprite::GetTarget_d606c0(a_call);
    if (!sprite || a_call.argCount < 1) {
        return;
    }
    GASStringContext* context = &a_call.env->stringContext;
    GASObjectInterface* pointObject = a_call.Arg(0).ToObjectInterface_d0e5f0(a_call.env);
    if (!pointObject) {
        return;
    }

    GASValue x;
    GASValue y;
    pointObject->GetMember(context, context->GetBuiltin(GASGlobalContext::kX), &x);
    pointObject->GetMember(context, context->GetBuiltin(GASGlobalContext::kY), &y);
    if (!x.IsNumber() || !y.IsNumber()) {
        return;
    }

    const GPointF pixelPoint(static_cast<float>(x.ToNumber_d0e090(a_call.env)), static_cast<float>(y.ToNumber_d0e090(a_call.env)));
    GPointF twipPoint(pixelPoint.x * GASMovieClipProto::kTwipsPerPixel, pixelPoint.y * GASMovieClipProto::kTwipsPerPixel);
    StageToClip(sprite, &twipPoint);

    pointObject->SetBuiltinMember(context, GASGlobalContext::kX, GASValue(TwipsToPixels(twipPoint.x)));
    pointObject->SetBuiltinMember(context, GASGlobalContext::kY, GASValue(TwipsToPixels(twipPoint.y)));
}
