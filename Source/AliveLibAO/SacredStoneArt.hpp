#pragma once

#include "AnimResources.hpp"
#include "Layer.hpp"
#include <memory>

enum class EReliveLevelIds : s16;
class Animation;
class AnimationAttributesAndFrames;
class ResourceManagerWrapper;
struct PngData;

namespace AO {

enum class SacredStoneVariant : u8
{
    Core,
    Industrial,
    Paramonia,
    Scrabania,
};

struct SacredStoneArt final
{
    AnimId mAnimation;
    // AO world coordinates at full scale, relative to the ground anchor.
    s16 mCentreOffsetX;
    s16 mCentreOffsetY;
};

// Stockyard placement data can override the default Core variant.
SacredStoneVariant SacredStoneVariantForLevel(EReliveLevelIds level);
const SacredStoneArt& GetSacredStoneArt(SacredStoneVariant variant);
Layer SacredStoneRenderLayer(bool fullScale);
// Initialize a static sprite to render at its ground anchor; the owner cleans up the Animation.
void InitSacredStoneAnimation(Animation& animation, ResourceManagerWrapper& resources, SacredStoneVariant variant, bool fullScale);

const char* SacredStoneAnimationName(AnimId id);
bool LoadBundledSacredStoneAnimation(AnimId id, std::shared_ptr<AnimationAttributesAndFrames>& animation, std::shared_ptr<PngData>& png);

} // namespace AO
