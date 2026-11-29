#include "stdafx.h"
#include "SacredStoneArt.hpp"
#include "Animation.hpp"
#include "MapWrapper.hpp"
#include "PsxDisplay.hpp"
#include "ResourceManagerWrapper.hpp"
#include "data_conversion/AnimationConverter.hpp"
#include "data_conversion/PNGFile.hpp"
#include "SacredStoneSprites.hpp"

namespace AO {

namespace {

struct BundledStone final
{
    SacredStoneArt mArt;
    const char* mName;
    const u8* mPng;
    size_t mSize;
};

constexpr BundledStone kStones[] = {
    {{AnimId::SacredStoneCore, 0, -36}, "SacredStoneCore", kSacredStoneCorePng, sizeof(kSacredStoneCorePng)},
    {{AnimId::SacredStoneIndustrial, -1, -37}, "SacredStoneIndustrial", kSacredStoneIndustrialPng, sizeof(kSacredStoneIndustrialPng)},
    {{AnimId::SacredStoneParamonia, -1, -44}, "SacredStoneParamonia", kSacredStoneParamoniaPng, sizeof(kSacredStoneParamoniaPng)},
    {{AnimId::SacredStoneScrabania, 0, -41}, "SacredStoneScrabania", kSacredStoneScrabaniaPng, sizeof(kSacredStoneScrabaniaPng)},
};

const BundledStone* FindBundledStone(AnimId id)
{
    for (const BundledStone& stone : kStones)
    {
        if (stone.mArt.mAnimation == id)
        {
            return &stone;
        }
    }
    return nullptr;
}

} // namespace

SacredStoneVariant SacredStoneVariantForLevel(EReliveLevelIds level)
{
    switch (level)
    {
        case EReliveLevelIds::eRuptureFarms:
        case EReliveLevelIds::eRuptureFarmsReturn:
        case EReliveLevelIds::eBoardRoom:
            return SacredStoneVariant::Industrial;
        case EReliveLevelIds::eForest:
        case EReliveLevelIds::eForestTemple:
        case EReliveLevelIds::eForestChase:
            return SacredStoneVariant::Paramonia;
        case EReliveLevelIds::eDesert:
        case EReliveLevelIds::eDesertTemple:
        case EReliveLevelIds::eDesertEscape:
            return SacredStoneVariant::Scrabania;
        default:
            return SacredStoneVariant::Core;
    }
}

const SacredStoneArt& GetSacredStoneArt(SacredStoneVariant variant)
{
    return kStones[static_cast<size_t>(variant)].mArt;
}

Layer SacredStoneRenderLayer(bool fullScale)
{
    return fullScale ? Layer::eLayer_FallingItemDoorFlameRollingBallPortalClip_Half_31
                     : Layer::eLayer_DoorFlameRollingBallFallingItemPortalClip_Half_12;
}

void InitSacredStoneAnimation(Animation& animation, ResourceManagerWrapper& resources, SacredStoneVariant variant, bool fullScale)
{
    animation.Init(resources.LoadAnimation(GetSacredStoneArt(variant).mAnimation), nullptr);
    animation.SetFrame(0);
    animation.SetAnimate(false);
    animation.SetSpriteScale(fullScale ? FP_FromInteger(1) : FP_FromDouble(0.5));
    animation.SetRenderLayer(SacredStoneRenderLayer(fullScale));
    animation.SetBlending(false);
    animation.SetRGB(128, 128, 128);
}

const char* SacredStoneAnimationName(AnimId id)
{
    const BundledStone* stone = FindBundledStone(id);
    return stone ? stone->mName : nullptr;
}

bool LoadBundledSacredStoneAnimation(AnimId id, std::shared_ptr<AnimationAttributesAndFrames>& animation, std::shared_ptr<PngData>& png)
{
    const BundledStone* stone = FindBundledStone(id);
    if (!stone)
    {
        return false;
    }

    png = std::make_shared<PngData>();
    png->mPal = std::make_shared<AnimationPal>();
    PNGFile::DecodeIndexed(stone->mPng, stone->mSize, *png->mPal, png->mPixels, png->mWidth, png->mHeight);

    animation = std::make_shared<AnimationAttributesAndFrames>();
    animation->mAttributes.mFrameRate = 1;
    animation->mAttributes.mMaxWidth = png->mWidth;
    animation->mAttributes.mMaxHeight = png->mHeight;
    PerFrameInfo& frame = animation->mFrames.emplace_back();
    frame.mWidth = frame.mSpriteWidth = png->mWidth;
    frame.mHeight = frame.mSpriteHeight = png->mHeight;
    frame.mXOffset = -PCToPsxX(static_cast<s32>(frame.mWidth / 2), 20);
    frame.mYOffset = -static_cast<s32>(frame.mHeight);
    frame.mBoundMin = {frame.mXOffset, frame.mYOffset};
    frame.mBoundMax = {PCToPsxX(static_cast<s32>(frame.mWidth), 20) + frame.mXOffset - 1, -1};
    return true;
}

} // namespace AO
