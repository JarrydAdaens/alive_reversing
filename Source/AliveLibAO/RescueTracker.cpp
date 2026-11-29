#include "stdafx.h"
#include "RescueTracker.hpp"
#include "PsxDisplay.hpp"
#include "RescueTrackerSprites.hpp"
#include "data_conversion/AnimationConverter.hpp"
#include "data_conversion/PNGFile.hpp"

namespace AO {

namespace {

constexpr s16 kColumns = 7;
constexpr s16 kCellWidth = 22;
constexpr s16 kCellHeight = 15;
constexpr s16 kIconHeight = 11;
constexpr s16 kRight = 620;
constexpr s16 kPanelWidth = kColumns * kCellWidth + 16;
constexpr Layer kLayer = Layer::eLayer_Text_42;

AnimResource BuildIcon(const u8* bytes, std::size_t length, bool silhouette)
{
    auto png = std::make_shared<PngData>();
    png->mPal = std::make_shared<AnimationPal>();
    PNGFile::DecodeIndexed(bytes, length, *png->mPal, png->mPixels, png->mWidth, png->mHeight);
    if (silhouette)
    {
        // Preserve the saved face's outline and clear the interior detail.
        // Give the one-source-pixel edge enough contrast against the pause panel.
        const auto source = png->mPixels;
        auto filled = [&](u32 x, u32 y)
        {
            return !png->mPal->mPal[source[y * png->mWidth + x]].IsTransparent();
        };
        for (u32 y = 0; y < png->mHeight; ++y)
        {
            for (u32 x = 0; x < png->mWidth; ++x)
            {
                auto& pixel = png->mPixels[y * png->mWidth + x];
                if (!filled(x, y))
                {
                    pixel = 0;
                    continue;
                }
                const bool edge = x == 0 || x + 1 == png->mWidth || y == 0 || y + 1 == png->mHeight
                    || !filled(x - 1, y) || !filled(x + 1, y) || !filled(x, y - 1) || !filled(x, y + 1);
                pixel = edge ? 2 : 1;
            }
        }
        png->mPal->mPal[0] = {0, 0, 0, 0};
        png->mPal->mPal[1] = {63, 65, 70, 0};
        png->mPal->mPal[2] = {122, 125, 132, 0};
    }

    auto frames = std::make_shared<AnimationAttributesAndFrames>();
    auto& frame = frames->mFrames.emplace_back();
    frame.mWidth = frame.mSpriteWidth = png->mWidth;
    frame.mHeight = frame.mSpriteHeight = png->mHeight;
    return AnimResource(AnimId::None, frames, png);
}

} // namespace

RescueTracker::RescueTracker()
{
    // Each static sprite only supplies texture and palette data to the renderer.
    // It doesn't enter the engine's animation tick list.
    mSprites[0].mAnimRes = BuildIcon(kRescueTrackerSavedPng, sizeof(kRescueTrackerSavedPng), false);
    mSprites[1].mAnimRes = BuildIcon(kRescueTrackerDeadPng, sizeof(kRescueTrackerDeadPng), false);
    mSprites[2].mAnimRes = BuildIcon(kRescueTrackerSavedPng, sizeof(kRescueTrackerSavedPng), true);
}

void RescueTracker::Render(OrderingTable& ot, const RescueAreaProgress& progress)
{
    const std::size_t total = static_cast<std::size_t>(progress.mSaved) + progress.mDead + progress.mRemaining;
    if (!progress.mComplete || total == 0 || total > mIcons.size())
    {
        return;
    }

    const auto rows = static_cast<s16>((total + kColumns - 1) / kColumns);
    const s16 top = static_cast<s16>(120 - (rows * kCellHeight + 12) / 2);
    const s16 left = kRight - kPanelWidth;
    std::size_t item = 0;
    const std::array<u16, 3> counts{progress.mSaved, progress.mDead, progress.mRemaining};
    for (std::size_t kind = 0; kind < counts.size(); ++kind)
    {
        auto& sprite = mSprites[kind];
        const auto& png = *sprite.mAnimRes.mPngPtr;
        // The 640x240 framebuffer displays at 4:3, so double the pixel width
        // to retain the source aspect ratio on the player's screen.
        const auto width = static_cast<s16>((2 * kIconHeight * png.mWidth + png.mHeight / 2) / png.mHeight);
        for (u16 index = 0; index < counts[kind]; ++index, ++item)
        {
            const auto column = static_cast<s16>(item % kColumns);
            const auto row = static_cast<s16>(item / kColumns);
            const auto x = static_cast<s16>(left + 8 + column * kCellWidth + (kCellWidth - width) / 2);
            const auto y = static_cast<s16>(top + 6 + row * kCellHeight + (kCellHeight - kIconHeight) / 2);
            auto& icon = mIcons[item];
            icon.mAnim = &sprite;
            icon.SetSemiTransparent(false);
            icon.SetShadeTex(true);
            icon.SetXY0(x, y);
            icon.SetXY1(static_cast<s16>(x + width), y);
            icon.SetXY2(x, static_cast<s16>(y + kIconHeight));
            icon.SetXY3(static_cast<s16>(x + width), static_cast<s16>(y + kIconHeight));
            ot.Add(kLayer, &icon);
        }
    }

    const auto bottom = static_cast<s16>(top + rows * kCellHeight + 12);
    mBackground.SetRGB0(14, 14, 17);
    mBackground.SetRGB1(14, 14, 17);
    mBackground.SetRGB2(14, 14, 17);
    mBackground.SetRGB3(14, 14, 17);
    mBackground.SetXY0(left, top);
    mBackground.SetXY1(kRight, top);
    mBackground.SetXY2(left, bottom);
    mBackground.SetXY3(kRight, bottom);
    ot.Add(kLayer, &mBackground);
}

} // namespace AO
