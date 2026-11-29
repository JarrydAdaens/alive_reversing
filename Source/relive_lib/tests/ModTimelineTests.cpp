#include <gtest/gtest.h>

#include "../AliveLibAO/SaveGame.hpp"
#include "data_conversion/AOSaveSerialization.hpp"

namespace AO {

namespace {

SaveData MakeNamedSave()
{
    SaveData save{};
    save.mCurrentLevel = EReliveLevelIds::eRuptureFarms;
    save.mCurrentPath = 15;
    save.mCurrentCamera = 3;
    save.mRescuedMudokons = 4;
    auto& timeline = save.mModTimeline.emplace();
    timeline.mRescueProgress.mOutcomes.emplace(Guid::NewGuidFromTlvInfo(1), RescueOutcome::eSaved);
    timeline.mRescueProgress.mOutcomes.emplace(Guid::NewGuidFromTlvInfo(2), RescueOutcome::eDead);
    timeline.mRescueProgress.mIncompleteAreas.insert(RescueArea::eRuptureFarms);
    timeline.mSacredStones.Activate(Guid::NewGuidFromTlvInfo(3));
    timeline.mSacredStones.Activate(Guid::NewGuidFromTlvInfo(4));
    return save;
}

} // namespace

TEST(ModTimelineTest, NamedJsonRoundTripsRescueOutcomesAndCheckpointHistory)
{
    const auto save = MakeNamedSave();
    const nlohmann::json encoded = save;
    const auto restored = encoded.get<SaveData>();
    ASSERT_TRUE(restored.mModTimeline);

    const auto& expected = *save.mModTimeline;
    const auto& actual = *restored.mModTimeline;
    EXPECT_EQ(actual.mRescueProgress.mOutcomes, expected.mRescueProgress.mOutcomes);
    EXPECT_EQ(actual.mRescueProgress.mIncompleteAreas, expected.mRescueProgress.mIncompleteAreas);
    EXPECT_EQ(actual.mSacredStones.mActive, expected.mSacredStones.mActive);
    EXPECT_EQ(actual.mSacredStones.mUsed, expected.mSacredStones.mUsed);
    EXPECT_EQ(restored.mCurrentCamera, 3);
    EXPECT_EQ(restored.mRescuedMudokons, 4);
}

TEST(ModTimelineTest, MissingOrUnsupportedMetadataLeavesBaseSaveReadable)
{
    nlohmann::json encoded = MakeNamedSave();
    encoded.erase("mod_timeline");
    auto restored = encoded.get<SaveData>();
    EXPECT_FALSE(restored.mModTimeline);
    EXPECT_EQ(restored.mRescuedMudokons, 4);

    nlohmann::json unsupported = MakeNamedSave();
    unsupported["mod_timeline"]["version"] = 2;
    unsupported.get_to(restored);
    EXPECT_FALSE(restored.mModTimeline);
    EXPECT_EQ(restored.mCurrentCamera, 3);
}

TEST(ModTimelineTest, MalformedRescueOrCheckpointDataFallsBackAsOneUnit)
{
    const nlohmann::json encoded = MakeNamedSave();
    const auto& timeline = encoded.at("mod_timeline");
    for (const auto& badOutcome : {nlohmann::json(-1), nlohmann::json(1.0), nlohmann::json(256)})
    {
        auto malformed = encoded;
        malformed["mod_timeline"]["rescue_outcomes"][1][1] = badOutcome;
        const auto restored = malformed.get<SaveData>();
        EXPECT_FALSE(restored.mModTimeline);
        EXPECT_EQ(restored.mCurrentCamera, 3);
    }

    auto malformed = encoded;
    malformed["mod_timeline"]["active_checkpoint"] = "{1-0}";
    EXPECT_FALSE(malformed.get<SaveData>().mModTimeline);

    malformed["mod_timeline"] = timeline;
    malformed["mod_timeline"]["used_checkpoints"].push_back(timeline.at("active_checkpoint"));
    EXPECT_FALSE(malformed.get<SaveData>().mModTimeline);

    malformed["mod_timeline"] = timeline;
    malformed["mod_timeline"]["incomplete_rescue_areas"][0] = -1;
    EXPECT_FALSE(malformed.get<SaveData>().mModTimeline);

    malformed["mod_timeline"] = timeline;
    malformed["mod_timeline"].erase("used_checkpoints");
    EXPECT_FALSE(malformed.get<SaveData>().mModTimeline);
}

} // namespace AO
