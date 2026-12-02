#include "../AliveLibAO/RescueProgress.hpp"
#include "../AliveLibAO/SaveGame.hpp"
#include "BinaryPath.hpp"
#include "data_conversion/relive_tlvs.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

namespace {

using AO::RescueProgress;
using Level = EReliveLevelIds;
using Paths = std::vector<std::unique_ptr<BinaryPath>>;

std::unique_ptr<BinaryPath> MakePath(u32 pathId, u32 firstId, u32 workers, bool addHelpers = false)
{
    auto path = std::make_unique<BinaryPath>("rescue-test", pathId);
    auto camera = std::make_unique<BinaryPath::CamEntry>();
    for (u32 i = 0; i < workers; ++i)
    {
        auto mudokon = std::make_unique<relive::Path_Mudokon>();
        mudokon->mId = Guid::NewGuidFromTlvInfo(firstId + i);
        mudokon->mJob = relive::Path_Mudokon::MudJobs::eSitScrub;
        camera->AddTLV(std::move(mudokon));
    }
    if (addHelpers)
    {
        auto chanter = std::make_unique<relive::Path_Mudokon>();
        chanter->mId = Guid::NewGuidFromTlvInfo(1001);
        chanter->mJob = relive::Path_Mudokon::MudJobs::eSitChant;
        camera->AddTLV(std::move(chanter));
        auto ringGiver = std::make_unique<relive::Path_RingMudokon>();
        ringGiver->mId = Guid::NewGuidFromTlvInfo(1002);
        camera->AddTLV(std::move(ringGiver));
    }
    path->GetCameras().push_back(std::move(camera));
    return path;
}

void ExpectCounts(const RescueProgress& tracker, Level level, u32 path, u16 saved, u16 dead, u16 remaining)
{
    const auto counts = tracker.Query(level, path);
    EXPECT_TRUE(counts.mComplete);
    EXPECT_EQ(counts.mSaved, saved);
    EXPECT_EQ(counts.mDead, dead);
    EXPECT_EQ(counts.mRemaining, remaining);
}

TEST(RescueProgressTest, DistinctOutcomesSurviveRevisitingBothFactoryPaths)
{
    RescueProgress tracker;
    Paths firstVisit;
    firstVisit.push_back(MakePath(15, 100, 25, true));
    firstVisit.push_back(MakePath(20, 200, 3));
    tracker.ObserveLevel(Level::eRuptureFarms, firstVisit);
    ExpectCounts(tracker, Level::eRuptureFarms, 15, 0, 0, 28);

    tracker.RecordSaved(Guid::NewGuidFromTlvInfo(100));
    tracker.RecordSaved(Guid::NewGuidFromTlvInfo(200));
    tracker.RecordSaved(Guid::NewGuidFromTlvInfo(200));
    tracker.RecordDeath(Guid::NewGuidFromTlvInfo(100));
    tracker.RecordDeath(Guid::NewGuidFromTlvInfo(101));
    tracker.RecordDeath(Guid::NewGuidFromTlvInfo(101));
    tracker.RecordDeath(Guid::NewGuidFromTlvInfo(1001));
    tracker.RecordSaved(Guid::NewGuidFromTlvInfo(1002));
    tracker.RecordSaved(Guid::NewGuidFromTlvInfo(9001));
    ExpectCounts(tracker, Level::eRuptureFarms, 20, 2, 1, 25);

    Paths returnVisit;
    returnVisit.push_back(MakePath(15, 300, 25));
    tracker.ObserveLevel(Level::eRuptureFarmsReturn, returnVisit);
    tracker.ObserveLevel(Level::eRuptureFarms, firstVisit);
    ExpectCounts(tracker, Level::eRuptureFarms, 15, 2, 1, 25);
    ExpectCounts(tracker, Level::eRuptureFarmsReturn, 15, 0, 0, 25);
    EXPECT_EQ(tracker.GetSnapshot().mOutcomes.size(), 3u);
}

TEST(RescueProgressTest, DistinguishesKnownEmptyAndIncompleteAreas)
{
    RescueProgress tracker;
    Paths paths;
    paths.push_back(MakePath(1, 100, 0, true));
    tracker.ObserveLevel(Level::eLines, paths);
    ExpectCounts(tracker, Level::eLines, 1, 0, 0, 0);
    EXPECT_FALSE(tracker.Query(Level::eLines, 2).mComplete);
    EXPECT_FALSE(tracker.Query(Level::eRuptureFarms, 15).mComplete);

    Paths incomplete;
    incomplete.push_back(MakePath(15, 200, 27));
    tracker.ObserveLevel(Level::eRuptureFarms, incomplete);
    EXPECT_FALSE(tracker.Query(Level::eRuptureFarms, 15).mComplete);
    incomplete.push_back(MakePath(20, 200, 1));
    tracker.ObserveLevel(Level::eRuptureFarms, incomplete);
    EXPECT_FALSE(tracker.Query(Level::eRuptureFarms, 15).mComplete);
}

TEST(RescueProgressTest, ExplicitFactoryLossLeavesStockyardRosterAndSavedWorkersIntact)
{
    RescueProgress tracker;
    Paths paths;
    paths.push_back(MakePath(15, 100, 28));
    tracker.ObserveLevel(Level::eRuptureFarms, paths);
    Paths stockyards;
    stockyards.push_back(MakePath(2, 200, 8));
    stockyards.push_back(MakePath(6, 300, 4));
    tracker.ObserveLevel(Level::eStockYards, stockyards);

    tracker.RecordSaved(Guid::NewGuidFromTlvInfo(100));
    tracker.RecordDeath(Guid::NewGuidFromTlvInfo(101));
    const auto beforeLoss = tracker.GetSnapshot();
    tracker.RecordFirstRuptureFarmsLoss();
    tracker.RecordFirstRuptureFarmsLoss();
    ExpectCounts(tracker, Level::eRuptureFarms, 15, 1, 27, 0);
    ExpectCounts(tracker, Level::eStockYards, 2, 0, 0, 12);
    ExpectCounts(tracker, Level::eStockYards, 6, 0, 0, 12);

    tracker.RestoreSnapshot(beforeLoss);
    ExpectCounts(tracker, Level::eRuptureFarms, 15, 1, 1, 26);
}

TEST(RescueProgressTest, SnapshotCarriesIncompleteChaptersSeparatelyFromRoster)
{
    RescueProgress tracker;
    tracker.MarkAreaIncomplete(Level::eRuptureFarms, 20);
    tracker.MarkAreaIncomplete(Level::eLines, 1);
    tracker.RecordFirstRuptureFarmsLoss();
    const auto legacy = tracker.GetSnapshot();
    EXPECT_EQ(legacy.mIncompleteAreas.size(), 1u);
    EXPECT_TRUE(legacy.mOutcomes.empty());

    Paths firstVisit;
    firstVisit.push_back(MakePath(15, 100, 28));
    tracker.ObserveLevel(Level::eRuptureFarms, firstVisit);
    EXPECT_FALSE(tracker.Query(Level::eRuptureFarms, 15).mComplete);

    tracker.Reset();
    ExpectCounts(tracker, Level::eRuptureFarms, 15, 0, 0, 28);
    tracker.RestoreSnapshot(legacy);
    EXPECT_FALSE(tracker.Query(Level::eRuptureFarms, 15).mComplete);
}

TEST(RescueProgressTest, RecoversLegacyRescuesAndContinuesTrackingAfterRestore)
{
    RescueProgress tracker;
    Paths paths;
    paths.push_back(MakePath(15, 100, 26));
    paths.push_back(MakePath(20, 126, 2));
    tracker.ObserveLevel(Level::eRuptureFarms, paths);
    tracker.MarkAreaIncomplete(Level::eRuptureFarms, 15);

    AO::NamedSaveWorld world;
    for (u32 i = 100; i < 128; ++i)
    {
        world.mTlvs.emplace(Guid::NewGuidFromTlvInfo(i), AO::NamedSaveWorld::TlvState{i < 108 || i == 127});
    }
    auto snapshot = tracker.GetSnapshot();
    tracker.RecoverLegacyArea(snapshot, Level::eRuptureFarms, 15, world, 9, 0);
    tracker.RestoreSnapshot(snapshot);
    ExpectCounts(tracker, Level::eRuptureFarms, 20, 9, 0, 19);

    tracker.RecordSaved(Guid::NewGuidFromTlvInfo(100));
    tracker.RecordDeath(Guid::NewGuidFromTlvInfo(126));
    ExpectCounts(tracker, Level::eRuptureFarms, 20, 9, 1, 18);
    tracker.RestoreSnapshot(snapshot);
    ExpectCounts(tracker, Level::eRuptureFarms, 15, 9, 0, 19);
}

TEST(RescueProgressTest, LegacyRecoveryRequiresCompleteWorldAndUnambiguousOutcomes)
{
    RescueProgress tracker;
    Paths paths;
    paths.push_back(MakePath(1, 100, 6));
    tracker.ObserveLevel(Level::eDesertTemple, paths);
    tracker.MarkAreaIncomplete(Level::eDesertTemple, 1);

    AO::NamedSaveWorld world;
    for (u32 i = 100; i < 106; ++i)
    {
        world.mTlvs.emplace(Guid::NewGuidFromTlvInfo(i), AO::NamedSaveWorld::TlvState{});
    }
    auto snapshot = tracker.GetSnapshot();
    auto& first = world.mTlvs.at(Guid::NewGuidFromTlvInfo(100));
    first.mDestroyed = true;
    tracker.RecoverLegacyArea(snapshot, Level::eDesertTemple, 1, world, 36, 3);
    EXPECT_TRUE(snapshot.mOutcomes.empty());
    EXPECT_FALSE(snapshot.mIncompleteAreas.empty());

    first.mDestroyed = false;
    tracker.RecoverLegacyArea(snapshot, Level::eDesertTemple, 1, world, 36, 3);
    tracker.RestoreSnapshot(snapshot);
    ExpectCounts(tracker, Level::eDesertTemple, 1, 0, 0, 6);

    tracker.MarkAreaIncomplete(Level::eDesertTemple, 1);
    snapshot = tracker.GetSnapshot();
    world.mTlvs.erase(Guid::NewGuidFromTlvInfo(105));
    tracker.RecoverLegacyArea(snapshot, Level::eDesertTemple, 1, world, 36, 3);
    EXPECT_FALSE(snapshot.mIncompleteAreas.empty());
}

TEST(RescueProgressTest, DISABLED_ConvertedStockCampaignMatchesNinetyNineWorkerContract)
{
    const char* stockLevels = std::getenv("RELIVE_AO_STOCK_LEVELS");
    ASSERT_TRUE(stockLevels && *stockLevels) << "Set RELIVE_AO_STOCK_LEVELS to a converted stock Oddysee levels directory";

    const struct
    {
        const char* mDirectory;
        Level mLevel;
    } levels[] = {
        {"rupture_farms", Level::eRuptureFarms},
        {"stock_yards", Level::eStockYards},
        {"monsaic_lines", Level::eLines},
        {"paramonia", Level::eForest},
        {"paramonia_temple", Level::eForestTemple},
        {"paramonia_temple_escape", Level::eForestChase},
        {"scrabania", Level::eDesert},
        {"scrabania_temple", Level::eDesertTemple},
        {"scrabania_temple_escape", Level::eDesertEscape},
        {"stock_yards_return", Level::eStockYardsReturn},
        {"rupture_farms_return", Level::eRuptureFarmsReturn},
        {"board_room", Level::eBoardRoom},
    };

    RescueProgress tracker;
    std::set<Guid> stockWorkerIds;
    std::map<AO::RescueArea, u16> totals;
    for (const auto& level : levels)
    {
        SCOPED_TRACE(level.mDirectory);
        const std::filesystem::path levelDirectory = std::filesystem::path(stockLevels) / level.mDirectory;
        std::ifstream levelInfo(levelDirectory / "level_info.json");
        ASSERT_TRUE(levelInfo.is_open());
        const auto manifest = nlohmann::json::parse(levelInfo);
        Paths paths;
        for (const auto& entry : manifest.at("paths"))
        {
            const auto pathName = entry.at("path_id").get<std::string>();
            const auto pathFile = levelDirectory / pathName / "path.json";
            std::ifstream file(pathFile);
            ASSERT_TRUE(file.is_open()) << pathFile;
            auto pathJson = nlohmann::json::parse(file);
            auto path = std::make_unique<BinaryPath>(pathFile.string(), pathJson.at("map").at("path_id").get<u32>());
            path->CreateFromJson(pathJson);
            for (const auto& camera : path->GetCameras())
            {
                for (const auto& tlv : camera->mTlvs.mTlvs)
                {
                    if (tlv->mTlvType == ReliveTypes::eMudokon &&
                        static_cast<const relive::Path_Mudokon&>(*tlv).mJob != relive::Path_Mudokon::MudJobs::eSitChant)
                    {
                        EXPECT_TRUE(stockWorkerIds.insert(tlv->mId).second) << tlv->mId.ToString();
                    }
                }
            }
            paths.push_back(std::move(path));
        }

        tracker.ObserveLevel(level.mLevel, paths);
        for (const auto& path : paths)
        {
            const auto area = RescueProgress::AreaFor(level.mLevel, path->GetPathId());
            const auto counts = tracker.Query(level.mLevel, path->GetPathId());
            EXPECT_TRUE(counts.mComplete) << "path " << path->GetPathId();
            totals.try_emplace(area, counts.mRemaining);
        }
    }

    EXPECT_EQ(stockWorkerIds.size(), 99u);
    using AO::RescueArea;
    const std::map<RescueArea, u16> expected = {
        {RescueArea::eNoRescues, 0},
        {RescueArea::eRuptureFarms, 28},
        {RescueArea::eStockyardEscape, 12},
        {RescueArea::eParamonianTemple, 3},
        {RescueArea::eScrabanianTemple, 6},
        {RescueArea::eZulag1, 25},
        {RescueArea::eZulag2, 9},
        {RescueArea::eZulag3, 10},
        {RescueArea::eZulag4, 5},
        {RescueArea::eBoardRoom, 1},
    };
    EXPECT_EQ(expected, totals);
    for (const auto& id : stockWorkerIds)
    {
        tracker.RecordSaved(id);
    }
    EXPECT_EQ(tracker.GetSnapshot().mOutcomes.size(), 99u);
}

} // namespace
