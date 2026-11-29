#include <gtest/gtest.h>

#include "../AliveLibAO/SacredStoneCheckpoints.hpp"
#include "BinaryPath.hpp"
#include "MapWrapper.hpp"
#include "data_conversion/relive_tlvs.hpp"
#include "nlohmann/json.hpp"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>

namespace AO {
namespace {

using Level = EReliveLevelIds;

FP_Point Position(s32 x, s32 y)
{
    return {FP_FromInteger(x), FP_FromInteger(y)};
}

TEST(SacredStoneCheckpointTest, HistoryAlwaysHasAtMostOneActiveStone)
{
    SacredStoneCheckpointHistory history;
    const auto a = Guid::NewGuidFromTlvInfo(1);
    const auto b = Guid::NewGuidFromTlvInfo(2);
    EXPECT_EQ(history.State(a), SacredStoneState::Dormant);
    history.Activate(a);
    history.Activate(a);
    EXPECT_TRUE(history.mUsed.empty());
    EXPECT_EQ(history.State(a), SacredStoneState::Active);
    history.Activate(b);
    EXPECT_EQ(history.State(a), SacredStoneState::Used);
    EXPECT_EQ(history.State(b), SacredStoneState::Active);
    history.Activate(a);
    EXPECT_EQ(history.State(b), SacredStoneState::Used);
    EXPECT_EQ(history.State(a), SacredStoneState::Active);
    EXPECT_EQ(history.mUsed, (std::set<Guid>{b}));
    history.Activate({});
    EXPECT_EQ(history.mActive, a);
}

TEST(SacredStoneCheckpointTest, ContactRequiresTravelIntoTheVisibleFootprint)
{
    const PSX_RECT footprint{30, 30, 50, 80};
    EXPECT_TRUE(EnteredSacredStoneFootprint(footprint, Position(22, 80), Position(38, 80)));
    EXPECT_TRUE(EnteredSacredStoneFootprint(footprint, Position(22, 67), Position(65, 67)));
    EXPECT_FALSE(EnteredSacredStoneFootprint(footprint, Position(22, 90), Position(65, 90)));
    EXPECT_FALSE(EnteredSacredStoneFootprint(footprint, Position(38, 66), Position(39, 66)));
    EXPECT_FALSE(EnteredSacredStoneFootprint(footprint, Position(38, 66), Position(38, 66)));
    EXPECT_FALSE(EnteredSacredStoneFootprint(footprint, Position(0, 66), Position(70, 66)));
}

TEST(SacredStoneCheckpointTest, DoorArrivalShiftsContactDownTheExitRoute)
{
    BinaryPath path("checkpoint-test", 6);
    auto room = std::make_unique<BinaryPath::CamEntry>();
    room->mName = "4";

    auto point = std::make_unique<relive::Path_ContinuePoint>();
    point->mId = Guid::NewGuidFromTlvInfo(42);
    point->mTopLeftX = 90;
    point->mBottomRightX = 110;
    point->mTopLeftY = 100;
    point->mBottomRightY = 200;
    room->AddTLV(std::move(point));

    auto door = std::make_unique<relive::Path_Door>();
    door->mTopLeftX = 92;
    door->mBottomRightX = 108;
    door->mTopLeftY = 120;
    door->mBottomRightY = 200;
    door->mExitDirection = relive::reliveXDirection::eRight;
    room->AddTLV(std::move(door));
    path.GetCameras().push_back(std::move(room));
    PathLine floor{};
    floor.mLineType = eFloor_0;
    floor.mRect = {50, 190, 230, 190};
    path.GetCollisions().push_back(floor);
    floor.mLineType = eBackgroundFloor_4;
    floor.mRect = {50, 120, 230, 120};
    path.GetCollisions().push_back(floor);

    const auto placements = BuildSacredStonePlacements(Level::eStockYards, path, 4);
    ASSERT_EQ(placements.size(), 2u);
    EXPECT_EQ(placements[0].mVariant, SacredStoneVariant::Industrial);
    EXPECT_EQ(placements[0].mGroundX, 130);
    EXPECT_EQ(placements[0].mGroundY, 190);
    EXPECT_TRUE(placements[0].mFullScale);
    EXPECT_FALSE(placements[1].mFullScale);
    EXPECT_FALSE(EnteredSacredStoneFootprint(placements[0].mFootprint, Position(100, 190), Position(100, 190)));
    EXPECT_TRUE(EnteredSacredStoneFootprint(placements[0].mFootprint, Position(100, 190), Position(122, 190)));
}

TEST(SacredStoneCheckpointTest, OrbCountsFollowLogicalActivation)
{
    EXPECT_EQ(SacredStoneOrbCount(SacredStoneState::Dormant), 0);
    EXPECT_EQ(SacredStoneOrbCount(SacredStoneState::Active), 3);
    EXPECT_EQ(SacredStoneOrbCount(SacredStoneState::Used), 1);
}

// Run explicitly against locally converted stock data, which remains outside Git.
TEST(SacredStoneCheckpointTest, DISABLED_StockContinuePointPlacements)
{
    const char* stock = std::getenv("RELIVE_AO_STOCK_LEVELS");
    ASSERT_TRUE(stock && *stock);
    const std::map<std::string, Level> levels = {
        {"board_room", Level::eBoardRoom},
        {"monsaic_lines", Level::eLines},
        {"paramonia", Level::eForest},
        {"paramonia_temple", Level::eForestTemple},
        {"paramonia_temple_escape", Level::eForestChase},
        {"rupture_farms", Level::eRuptureFarms},
        {"rupture_farms_return", Level::eRuptureFarmsReturn},
        {"scrabania", Level::eDesert},
        {"scrabania_temple", Level::eDesertTemple},
        {"scrabania_temple_escape", Level::eDesertEscape},
        {"stock_yards", Level::eStockYards},
        {"stock_yards_return", Level::eStockYardsReturn},
    };

    std::set<Guid> authored;
    std::set<Guid> placed;
    std::set<Guid> omitted;
    s32 outdoorStockyards = 0;
    s32 industrialStockyards = 0;
    s32 halfScale = 0;
    s32 copies = 0;
    for (const auto& [directory, level] : levels)
    {
        const auto levelRoot = std::filesystem::path(stock) / directory;
        std::ifstream manifestStream(levelRoot / "level_info.json");
        ASSERT_TRUE(manifestStream.is_open()) << directory;
        const auto manifest = nlohmann::json::parse(manifestStream);
        for (const auto& item : manifest.at("paths"))
        {
            const auto pathName = item.at("path_id").get<std::string>();
            const auto file = levelRoot / pathName / "path.json";
            std::ifstream stream(file);
            ASSERT_TRUE(stream.is_open()) << file;
            auto json = nlohmann::json::parse(stream);
            BinaryPath path(file.string(), json.at("map").at("path_id").get<u32>());
            path.CreateFromJson(json);
            for (const auto& camera : path.GetCameras())
            {
                const auto cameraId = path.CameraNameAsInteger(camera->mName.c_str());
                const auto placements = BuildSacredStonePlacements(level, path, cameraId);
                for (const auto& tlv : camera->mTlvs.mTlvs)
                {
                    if (tlv->mTlvType != ReliveTypes::eContinuePoint)
                    {
                        continue;
                    }
                    EXPECT_TRUE(authored.insert(tlv->mId).second);
                    const bool unreachable = IsUnreachableSacredStoneDuplicate(level, path.GetPathId(), cameraId, tlv->mId);
                    if (unreachable)
                    {
                        omitted.insert(tlv->mId);
                    }
                    const bool hasStone = std::any_of(placements.begin(), placements.end(), [&](const SacredStonePlacement& placement) {
                        return placement.mId == tlv->mId;
                    });
                    EXPECT_EQ(hasStone, !unreachable) << directory << " path " << pathName << " camera " << cameraId;
                    if (level == Level::eStockYards || level == Level::eStockYardsReturn)
                    {
                        const auto primary = std::find_if(placements.begin(), placements.end(), [&](const SacredStonePlacement& placement) {
                            return placement.mId == tlv->mId;
                        });
                        ASSERT_NE(primary, placements.end());
                        if (primary->mVariant == SacredStoneVariant::Industrial)
                        {
                            ++industrialStockyards;
                        }
                        else
                        {
                            EXPECT_EQ(primary->mVariant, SacredStoneVariant::Core);
                            ++outdoorStockyards;
                        }
                    }
                }
                for (const auto& placement : placements)
                {
                    placed.insert(placement.mId);
                    ++copies;
                    halfScale += placement.mFullScale ? 0 : 1;
                    EXPECT_LT(placement.mFootprint.x, placement.mFootprint.w);
                    EXPECT_LT(placement.mFootprint.y, placement.mFootprint.h);
                    EXPECT_TRUE(EnteredSacredStoneFootprint(placement.mFootprint,
                        Position(placement.mFootprint.x - 3, placement.mGroundY), Position(placement.mGroundX, placement.mGroundY)));
                }
            }
        }
    }

    EXPECT_EQ(authored.size(), 97u);
    EXPECT_EQ(placed.size(), 96u);
    EXPECT_EQ(omitted, (std::set<Guid>{Guid::NewGuidFromTlvInfo(0x0708114C)}));
    EXPECT_GT(halfScale, 0);
    EXPECT_GT(copies, 96);
    EXPECT_EQ(outdoorStockyards, 8);
    EXPECT_EQ(industrialStockyards, 2);
}

} // namespace
} // namespace AO
