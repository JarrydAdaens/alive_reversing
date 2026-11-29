#include "RescueTrackerSprites.hpp"
#include "data_conversion/AnimationConverter.hpp"
#include "data_conversion/PNGFile.hpp"

#include <gtest/gtest.h>

namespace {

void ExpectPreparedIcon(const u8* bytes, std::size_t size, bool yellow)
{
    AnimationPal palette;
    std::vector<u8> pixels;
    u32 width = 0;
    u32 height = 0;
    PNGFile::DecodeIndexed(bytes, size, palette, pixels, width, height);
    ASSERT_EQ(height, 32u);
    ASSERT_GE(width, 16u);
    ASSERT_LE(width, 28u);
    ASSERT_EQ(pixels.size(), width * height);

    std::size_t transparent = 0;
    std::size_t foreground = 0;
    for (u8 index : pixels)
    {
        auto color = palette.mPal[index];
        if (color.IsTransparent())
        {
            ++transparent;
        }
        else if (color.r > 160 && color.g > 120
            && (yellow ? color.g > color.b + 40 : color.b > 145))
        {
            ++foreground;
        }
    }
    EXPECT_GT(transparent, pixels.size() / 12);
    EXPECT_GT(foreground, pixels.size() / 10);
}

} // namespace

TEST(RescueTrackerArt, SavedFaceHasYellowForegroundAndTransparentEdges)
{
    ExpectPreparedIcon(kRescueTrackerSavedPng, sizeof(kRescueTrackerSavedPng), true);
}

TEST(RescueTrackerArt, DeadSkullHasWhiteForegroundAndTransparentEdges)
{
    ExpectPreparedIcon(kRescueTrackerDeadPng, sizeof(kRescueTrackerDeadPng), false);
}
