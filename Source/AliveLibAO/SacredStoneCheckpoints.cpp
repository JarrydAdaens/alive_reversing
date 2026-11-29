#include "stdafx_ao.h"
#include "SacredStoneCheckpoints.hpp"

#include "Animation.hpp"
#include "BaseMap.hpp"
#include "BinaryPath.hpp"
#include "GameObjects/ScreenManager.hpp"
#include "MapWrapper.hpp"
#include "PsxDisplay.hpp"
#include "data_conversion/AnimationConverter.hpp"
#include "data_conversion/relive_tlvs.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <cmath>

namespace AO {

namespace {

struct Ground final
{
    s32 mX;
    s32 mY;
    bool mFullScale;
};

s32 ElevationAt(const PathLine& line, s32 x)
{
    const PSX_RECT& points = line.mRect;
    const s64 rise = static_cast<s64>(points.h - points.y) * (x - points.x);
    return static_cast<s32>(points.y + rise / (points.w - points.x));
}

s32 AlignWithDoor(const BinaryPath::CamEntry& camera, const PathLine& line, const Ground& ground)
{
    for (const auto& object : camera.mTlvs.mTlvs)
    {
        if (object->mTlvType != ReliveTypes::eDoor)
        {
            continue;
        }
        const auto& door = static_cast<const relive::Path_Door&>(*object);
        const s32 doorX = door.MidPointX();
        const bool fullScale = door.mScale == relive::reliveScale::eFull;
        if (std::abs(ground.mX - doorX) > 25 || fullScale != ground.mFullScale
            || ground.mY < door.mTopLeftY - 16 || ground.mY > door.mBottomRightY + 16)
        {
            continue;
        }

        // Put the contact area ahead of Abe when a door deposits him inside the old TLV.
        const s32 exitDistance = ground.mFullScale ? 30 : 16;
        const s32 targetX = doorX + (door.mExitDirection == relive::reliveXDirection::eLeft ? -exitDistance : exitDistance);
        return std::clamp<s32>(targetX, std::min(line.mRect.x, line.mRect.w), std::max(line.mRect.x, line.mRect.w));
    }
    return ground.mX;
}

std::vector<Ground> FindGround(const BinaryPath::CamEntry& camera, const relive::Path_ContinuePoint& point,
                               const std::vector<PathLine>& lines)
{
    std::vector<Ground> grounds;
    for (const auto& line : lines)
    {
        const bool fullScale = line.mLineType == eFloor_0 || line.mLineType == eDynamicCollision_32;
        const bool halfScale = line.mLineType == eBackgroundFloor_4 || line.mLineType == eBackgroundDynamicCollision_36;
        const s32 left = std::min(line.mRect.x, line.mRect.w);
        const s32 right = std::max(line.mRect.x, line.mRect.w);
        if ((!fullScale && !halfScale) || right == left || point.mTopLeftX > right || point.mBottomRightX < left)
        {
            continue;
        }

        const s32 x = std::clamp(static_cast<s32>(point.MidPointX()), left, right);
        const s32 y = ElevationAt(line, x);
        if (y < point.mTopLeftY - 6 || y > point.mBottomRightY + 6)
        {
            continue;
        }
        const Ground ground{x, y, fullScale};
        const s32 alignedX = AlignWithDoor(camera, line, ground);
        grounds.push_back({alignedX, ElevationAt(line, alignedX), fullScale});
    }

    // A mod can author a checkpoint in the air. Its own rectangle supplies the anchor.
    if (grounds.empty())
    {
        grounds.push_back({point.MidPointX(), point.mBottomRightY, point.mScale != relive::Path_ContinuePoint::Scale::eHalf});
    }

    std::sort(grounds.begin(), grounds.end(), [&](const Ground& a, const Ground& b) {
        return std::abs(a.mY - point.mBottomRightY) < std::abs(b.mY - point.mBottomRightY);
    });
    return grounds;
}

SacredStoneVariant VariantFor(EReliveLevelIds level, u32 path, u32 camera)
{
    // These two Stockyard cameras still frame the factory and its fenced perimeter.
    if (level == EReliveLevelIds::eStockYards && path == 6 && (camera == 4 || camera == 6))
    {
        return SacredStoneVariant::Industrial;
    }
    return SacredStoneVariantForLevel(level);
}

bool ClipSegment(double start, double finish, double minCoord, double maxCoord, double& enter, double& leave)
{
    const double delta = finish - start;
    if (delta == 0)
    {
        return start >= minCoord && start <= maxCoord;
    }
    const double a = (minCoord - start) / delta;
    const double b = (maxCoord - start) / delta;
    enter = std::max(enter, std::min(a, b));
    leave = std::min(leave, std::max(a, b));
    return enter <= leave;
}

void InitStoneLight(Animation& light, const Animation& stone, const SacredStoneArt& art)
{
    const AnimResource& base = stone.mAnimRes;
    const auto& image = *base.mPngPtr;
    const auto& frame = *base.mJsonPtr->mFrames.begin();
    auto mask = std::make_shared<PngData>();
    mask->mWidth = image.mWidth;
    mask->mHeight = image.mHeight;
    mask->mPal = std::make_shared<AnimationPal>();
    for (u8 i = 1; i <= 24; ++i)
    {
        mask->mPal->mPal[i] = {static_cast<u8>(i / 4), static_cast<u8>(i / 2), i, 255};
    }

    mask->mPixels.resize(image.mPixels.size());
    const s32 centreX = PsxToPCX(static_cast<s16>(art.mCentreOffsetX - frame.mXOffset)) + static_cast<s32>(frame.mSpriteSheetX);
    const s32 centreY = art.mCentreOffsetY - frame.mYOffset + static_cast<s32>(frame.mSpriteSheetY);
    for (u32 y = 0; y < image.mHeight; ++y)
    {
        for (u32 x = 0; x < image.mWidth; ++x)
        {
            const auto index = static_cast<size_t>(y) * image.mWidth + x;
            if (image.mPal->mPal[image.mPixels[index]].IsTransparent())
            {
                continue;
            }
            const s32 dx = static_cast<s32>(x) - centreX;
            const s32 dy = static_cast<s32>(y) - centreY;
            // Blue is clipped to nontransparent stone pixels within a small ellipse.
            if (std::abs(dx) <= 30 && std::abs(dy) <= 25)
            {
                const s32 falloff = 24 - dx * dx / 38 - dy * dy / 26;
                mask->mPixels[index] = static_cast<u8>(std::max(0, falloff));
            }
        }
    }

    auto frames = base.mJsonPtr;
    light.Init(AnimResource{base.mId, frames, mask}, nullptr);
    light.SetFrame(0);
    light.SetAnimate(false);
    light.SetSpriteScale(stone.GetSpriteScale());
    light.SetRenderLayer(stone.GetRenderLayer());
    light.SetSemiTrans(true);
    light.SetBlendMode(relive::TBlendModes::eBlend_1);
    light.SetBlending(false);
}

AnimResource BlueChantOrb(ResourceManagerWrapper& resources)
{
    auto original = resources.LoadAnimation(AnimId::ChantOrb_Particle_Small);
    auto image = std::make_shared<PngData>(*original.mPngPtr);
    image->mPal = std::make_shared<AnimationPal>(*original.mPngPtr->mPal);
    for (auto& colour : image->mPal->mPal)
    {
        if (!colour.IsTransparent())
        {
            const u8 strength = std::max({colour.r, colour.g, colour.b});
            colour = {static_cast<u8>(strength / 3), static_cast<u8>(strength / 2), strength, 255};
        }
    }
    return {original.mId, original.mJsonPtr, image};
}

class SacredStoneVisual final : public BaseGameObject
{
public:
    SacredStoneVisual(const SacredStonePlacement& placement, const SacredStoneCheckpointHistory& history, BaseMap& map)
        : BaseGameObject(true, 0, map.GetResourceManager(), map)
        , mPlacement(placement)
        , mHistory(history)
    {
        SetUpdatable(false);
        SetDrawable(true);
        gObjListDrawables->Push_Back(this);
    }

    ~SacredStoneVisual() override
    {
        gObjListDrawables->Remove_Item(this);
        if (mInitialized)
        {
            for (auto& orb : mOrbs)
            {
                orb.VCleanUp();
            }
            mLight.VCleanUp();
            mStone.VCleanUp();
        }
    }

    void VScreenChanged() override
    {
        SetDead(true);
    }

    void VRender(OrderingTable& ot) override
    {
        if (!mResMan.GetOddyseeModPreferences().mSacredStoneCheckpoints || !gScreenManager)
        {
            return;
        }

        if (!mInitialized)
        {
            InitSacredStoneAnimation(mStone, mResMan, mPlacement.mVariant, mPlacement.mFullScale);
            InitStoneLight(mLight, mStone, GetSacredStoneArt(mPlacement.mVariant));
            const auto animation = BlueChantOrb(mResMan);
            for (auto& orb : mOrbs)
            {
                orb.Init(animation, nullptr);
                orb.SetAnimate(false);
                orb.SetSemiTrans(true);
                orb.SetBlendMode(relive::TBlendModes::eBlend_1);
                orb.SetBlending(false);
                orb.SetRenderLayer(mStone.GetRenderLayer());
                orb.SetSpriteScale(mStone.GetSpriteScale() * FP_FromDouble(0.50));
            }
            mInitialized = true;
        }

        const FP sx = FP_FromInteger(mPlacement.mGroundX) - gScreenManager->CamXPos();
        const FP sy = FP_FromInteger(mPlacement.mGroundY) - gScreenManager->CamYPos();

        const SacredStoneState state = mHistory.State(mPlacement.mId);
        const bool active = state == SacredStoneState::Active;
        const SacredStoneArt& art = GetSacredStoneArt(mPlacement.mVariant);
        const FP scale = mStone.GetSpriteScale();
        const FP centreX = sx + FP_FromInteger(art.mCentreOffsetX) * scale;
        const FP centreY = sy + FP_FromInteger(art.mCentreOffsetY) * scale;

        // Same-layer primitives draw newest first, so submit the stone behind its glow.
        for (s32 i = 0; i < SacredStoneOrbCount(state); ++i)
        {
            auto& orb = mOrbs[static_cast<size_t>(i)];
            const u8 phase = static_cast<u8>(sGnFrame * (active ? 3 : 2) + i * 85);
            const FP x = centreX + Math_Sine(phase) * FP_FromInteger(9) * scale;
            const FP y = centreY + Math_Cosine(phase) * FP_FromInteger(7) * scale;
            orb.SetFrame(static_cast<s32>((sGnFrame / 5 + i * 2) % orb.Get_Frame_Count()));
            if (active)
            {
                orb.SetRGB(56, 85, 128);
            }
            else
            {
                orb.SetRGB(18, 24, 36);
            }
            orb.VRender(FP_GetExponent(x), FP_GetExponent(y), ot, 0, 0);
        }
        if (state != SacredStoneState::Dormant)
        {
            const s16 glow = active ? 128 : 36;
            mLight.SetRGB(glow, glow, glow);
            mLight.VRender(FP_GetExponent(sx), FP_GetExponent(sy), ot, 0, 0);
        }
        mStone.VRender(FP_GetExponent(sx), FP_GetExponent(sy), ot, 0, 0);
    }

private:
    SacredStonePlacement mPlacement;
    const SacredStoneCheckpointHistory& mHistory;
    Animation mStone;
    Animation mLight;
    std::array<Animation, 3> mOrbs;
    bool mInitialized = false;
};

} // namespace

void SacredStoneCheckpointHistory::Activate(const Guid& id)
{
    if (!id.IsValid() || mActive == id)
    {
        return;
    }
    if (mActive.IsValid())
    {
        mUsed.insert(mActive);
    }
    mUsed.erase(id);
    mActive = id;
}

SacredStoneState SacredStoneCheckpointHistory::State(const Guid& id) const
{
    if (id.IsValid() && mActive == id)
    {
        return SacredStoneState::Active;
    }
    return mUsed.count(id) ? SacredStoneState::Used : SacredStoneState::Dormant;
}

bool IsUnreachableSacredStoneDuplicate(EReliveLevelIds level, u32 path, u32 camera, const Guid& id)
{
    // The retail Steam C14 zone 31 rectangle is above the camera and every route in
    // this room. Preserve its reachable same-zone C13 partner and the classic TLVs.
    return level == EReliveLevelIds::eDesert && path == 7 && camera == 14
        && id == Guid::NewGuidFromTlvInfo(0x0708114C);
}

std::vector<SacredStonePlacement> BuildSacredStonePlacements(EReliveLevelIds level, BinaryPath& path, u32 camera)
{
    std::vector<SacredStonePlacement> placements;
    for (const auto& entry : path.GetCameras())
    {
        if (!entry || path.CameraNameAsInteger(entry->mName.c_str()) != camera)
        {
            continue;
        }
        for (const auto& object : entry->mTlvs.mTlvs)
        {
            if (object->mTlvType != ReliveTypes::eContinuePoint || !object->mId.IsValid()
                || IsUnreachableSacredStoneDuplicate(level, path.GetPathId(), camera, object->mId))
            {
                continue;
            }

            const auto& point = static_cast<const relive::Path_ContinuePoint&>(*object);
            const auto grounds = FindGround(*entry, point, path.GetCollisions());
            const auto variant = VariantFor(level, path.GetPathId(), camera);
            for (const auto& ground : grounds)
            {
                const bool duplicate = std::any_of(placements.begin(), placements.end(), [&](const SacredStonePlacement& placed) {
                    return placed.mId == point.mId && placed.mFullScale == ground.mFullScale
                        && std::abs(placed.mGroundY - ground.mY) < (ground.mFullScale ? 88 : 44);
                });
                if (duplicate)
                {
                    continue;
                }

                const s32 halfWidth = ground.mFullScale ? 13 : 7;
                const s32 height = ground.mFullScale ? 59 : 29;
                placements.push_back({point.mId, variant, ground.mX, ground.mY, ground.mFullScale,
                    {static_cast<s16>(ground.mX - halfWidth), static_cast<s16>(ground.mY - height),
                        static_cast<s16>(ground.mX + halfWidth), static_cast<s16>(ground.mY + 6)}});
            }
        }
        break;
    }
    return placements;
}

bool EnteredSacredStoneFootprint(const PSX_RECT& footprint, const FP_Point& before, const FP_Point& after)
{
    const auto coordinate = [](FP point) { return FP_GetDouble(point); };
    const double x1 = coordinate(before.x);
    const double y1 = coordinate(before.y);
    const double x2 = coordinate(after.x);
    const double y2 = coordinate(after.y);

    if ((x1 == x2 && y1 == y2) || std::abs(x1 - x2) > 64 || std::abs(y1 - y2) > 64
        || (x1 >= footprint.x && x1 <= footprint.w && y1 >= footprint.y && y1 <= footprint.h))
    {
        return false;
    }

    double enter = 0;
    double leave = 1;
    return ClipSegment(x1, x2, footprint.x, footprint.w, enter, leave)
        && ClipSegment(y1, y2, footprint.y, footprint.h, enter, leave);
}

s32 SacredStoneOrbCount(SacredStoneState state)
{
    switch (state)
    {
        case SacredStoneState::Active: return 3;
        case SacredStoneState::Used: return 1;
        default: return 0;
    }
}

void SpawnSacredStoneVisual(const SacredStonePlacement& placement, const SacredStoneCheckpointHistory& history, BaseMap& map)
{
    relive_new SacredStoneVisual(placement, history, map);
}

} // namespace AO
