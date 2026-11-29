#include <gtest/gtest.h>
#include "../AliveLibAO/SacredStoneArt.hpp"
#include "GameType.hpp"
#include "MapWrapper.hpp"
#include "PsxDisplay.hpp"
#include "ResourceManagerWrapper.hpp"
#include "ScratchDir.hpp"
#include "data_conversion/AnimationConverter.hpp"
#include "data_conversion/PNGFile.hpp"
#include <algorithm>
#include <fstream>

namespace AO {

TEST(SacredStoneArtTest, FourBundledAnimationsLoadWithoutGameFiles)
{
    ScratchDir directory;
    ScopedCurrentDir currentDirectory(directory.Path());
    FileSystem files;
    ResourceManagerWrapper resources(files, "");
    const SacredStoneVariant variants[] = {
        SacredStoneVariant::Core, SacredStoneVariant::Industrial,
        SacredStoneVariant::Paramonia, SacredStoneVariant::Scrabania,
    };
    std::set<AnimId> animationIds;

    for (const auto variant : variants)
    {
        const SacredStoneArt& art = GetSacredStoneArt(variant);
        ASSERT_TRUE(animationIds.insert(art.mAnimation).second);
        resources.PendAnimation(art.mAnimation);
        const AnimResource resource = resources.LoadAnimation(art.mAnimation);
        ASSERT_EQ(resource.mId, art.mAnimation);
        ASSERT_EQ(resource.mJsonPtr->mFrames.size(), 1u);
        EXPECT_FALSE(resource.mJsonPtr->mAttributes.mLoop);

        const PerFrameInfo& frame = resource.mJsonPtr->mFrames.front();
        const PngData& image = *resource.mPngPtr;
        EXPECT_EQ(image.mHeight, 88u);
        EXPECT_EQ(frame.mHeight, image.mHeight);
        EXPECT_EQ(frame.mWidth, image.mWidth);
        EXPECT_EQ(frame.mYOffset + static_cast<s32>(frame.mHeight), 0);
        ASSERT_EQ(image.mPixels.size(), image.mWidth * image.mHeight);

        const auto x = PsxToPCX(static_cast<s32>(art.mCentreOffsetX) - frame.mXOffset);
        const auto y = static_cast<s32>(art.mCentreOffsetY) - frame.mYOffset;
        ASSERT_GE(x, 0);
        ASSERT_GE(y, 0);
        ASSERT_LT(static_cast<u32>(x), image.mWidth);
        ASSERT_LT(static_cast<u32>(y), image.mHeight);
        const auto centreIndex = image.mPixels[static_cast<size_t>(y) * image.mWidth + x];
        EXPECT_EQ(centreIndex, 0);
        EXPECT_EQ(image.mPal->mPal[centreIndex].r, 0);
        EXPECT_EQ(image.mPal->mPal[centreIndex].g, 0);
        EXPECT_EQ(image.mPal->mPal[centreIndex].b, 0);
        EXPECT_EQ(image.mPal->mPal[centreIndex].a, 0);
        EXPECT_GT(std::count_if(image.mPixels.begin(), image.mPixels.end(), [](u8 index) { return index != 0; }), 1000);
    }
}

TEST(SacredStoneArtTest, StandardModSearchPathCanOverrideABundledSprite)
{
    ScratchDir directory;
    ScopedCurrentDir currentDirectory(directory.Path());
    FileSystem files;
    const char* assetDirectory = "preview_mod/animations/sacred_stone";
    std::filesystem::create_directories(assetDirectory);
    AnimationPal palette;
    palette.mPal[1] = {78, 113, 126, 0};
    PNGFile png;
    png.Save(files, "preview_mod/animations/sacred_stone/SacredStoneCore.png", palette, {1, 1, 1, 1}, 2, 2);
    std::ofstream json("preview_mod/animations/sacred_stone/SacredStoneCore.json");
    json << R"({
        "attributes": {"frame_rate":1,"flip_x":false,"flip_y":false,"loop":false,"loop_start_frame":0,"max_width":2,"max_height":2},
        "frames": [{"x_offset":0,"y_offset":-2,"width":2,"height":2,
                    "sprite_width":2,"sprite_height":2,"sprite_sheet_x":0,"sprite_sheet_y":0,
                    "bound_min":{"x":0,"y":-2},"bound_max":{"x":1,"y":-1},"points_count":0}]
    })";
    json.close();
    ASSERT_TRUE(json);
    ResourceManagerWrapper resources(files, "preview_mod");
    resources.PendAnimation(AnimId::SacredStoneCore);
    const auto animation = resources.LoadAnimation(AnimId::SacredStoneCore);
    EXPECT_EQ(animation.mPngPtr->mWidth, 2u);
    EXPECT_EQ(animation.mPngPtr->mPixels, (std::vector<u8>{1, 1, 1, 1}));
}

TEST(SacredStoneArtTest, VariantsFollowOddyseeEnvironments)
{
    EXPECT_EQ(SacredStoneVariantForLevel(EReliveLevelIds::eLines), SacredStoneVariant::Core);
    EXPECT_EQ(SacredStoneVariantForLevel(EReliveLevelIds::eRuptureFarms), SacredStoneVariant::Industrial);
    EXPECT_EQ(SacredStoneVariantForLevel(EReliveLevelIds::eRuptureFarmsReturn), SacredStoneVariant::Industrial);
    EXPECT_EQ(SacredStoneVariantForLevel(EReliveLevelIds::eBoardRoom), SacredStoneVariant::Industrial);
    EXPECT_EQ(SacredStoneVariantForLevel(EReliveLevelIds::eForest), SacredStoneVariant::Paramonia);
    EXPECT_EQ(SacredStoneVariantForLevel(EReliveLevelIds::eForestTemple), SacredStoneVariant::Paramonia);
    EXPECT_EQ(SacredStoneVariantForLevel(EReliveLevelIds::eForestChase), SacredStoneVariant::Paramonia);
    EXPECT_EQ(SacredStoneVariantForLevel(EReliveLevelIds::eDesert), SacredStoneVariant::Scrabania);
    EXPECT_EQ(SacredStoneVariantForLevel(EReliveLevelIds::eDesertTemple), SacredStoneVariant::Scrabania);
    EXPECT_EQ(SacredStoneVariantForLevel(EReliveLevelIds::eDesertEscape), SacredStoneVariant::Scrabania);
    EXPECT_EQ(SacredStoneVariantForLevel(EReliveLevelIds::eStockYards), SacredStoneVariant::Core);
    EXPECT_EQ(SacredStoneVariantForLevel(EReliveLevelIds::eStockYardsReturn), SacredStoneVariant::Core);
    EXPECT_LT(SacredStoneRenderLayer(false), Layer::eLayer_AbeMenu_Half_13);
    EXPECT_LT(SacredStoneRenderLayer(true), Layer::eLayer_AbeMenu_32);
}

} // namespace AO
