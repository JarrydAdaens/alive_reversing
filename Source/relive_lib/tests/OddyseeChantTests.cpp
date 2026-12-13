#include "../AliveLibAE/Input.hpp"
#include "../AliveLibAO/ControllerRecording.hpp"
#include "../AliveLibAO/Input.hpp"
#include "../AliveLibAO/ModPreferences.hpp"
#include "ScratchDir.hpp"

#include <gtest/gtest.h>

namespace {

constexpr u32 kBumpers = 3u << 4;
constexpr u32 kTriggers = 12u << 4;

TEST(OddyseeChant, OnlyTheTwoExactShoulderPairsChant)
{
    for (u32 shoulders = 0; shoulders < 16; ++shoulders)
    {
        SCOPED_TRACE(shoulders);
        const u32 buttons = shoulders << 4;
        OddyseeChantMapping mapping;
        EXPECT_EQ(mapping.MapPadChant(buttons | 1u, true, false),
            buttons == kTriggers || buttons == kBumpers ? eChant : 0u);
        EXPECT_EQ(mapping.PossessionOnly(), buttons == kTriggers);

        OddyseeChantMapping moving;
        EXPECT_EQ(moving.MapPadChant(buttons, false, false), 0u);
        EXPECT_FALSE(moving.PossessionOnly());
    }
}

TEST(OddyseeChant, PossessionRemainsSafeThroughPairChangesAndKeyboardOverlap)
{
    OddyseeChantMapping mapping;
    EXPECT_EQ(mapping.MapPadChant(kTriggers, true, true), eChant);
    EXPECT_TRUE(mapping.PossessionOnly());
    EXPECT_EQ(mapping.MapPadChant(kBumpers, true, false), eChant);
    EXPECT_TRUE(mapping.PossessionOnly());
    EXPECT_EQ(mapping.MapPadChant(kBumpers | kTriggers, true, false), 0u);
    EXPECT_EQ(mapping.MapPadChant(kBumpers, true, false), eChant);
    EXPECT_TRUE(mapping.PossessionOnly());
    EXPECT_EQ(mapping.MapPadChant(0, true, true), 0u);
    EXPECT_TRUE(mapping.PossessionOnly());
    EXPECT_EQ(mapping.MapPadChant(0, true, false), 0u);
    EXPECT_FALSE(mapping.PossessionOnly());
    EXPECT_EQ(mapping.MapPadChant(kBumpers, true, false), eChant);
    EXPECT_FALSE(mapping.PossessionOnly());
}

TEST(OddyseeChant, SpiritCannotRearmByPassingThroughThreeShoulders)
{
    OddyseeChantMapping mapping;
    EXPECT_EQ(mapping.MapPadChant(kBumpers, true, false), eChant);
    EXPECT_FALSE(mapping.PossessionOnly());
    EXPECT_EQ(mapping.MapPadChant(kBumpers | (1u << 6), true, false), 0u);
    EXPECT_EQ(mapping.MapPadChant(kBumpers, true, false), eChant);
    EXPECT_TRUE(mapping.PossessionOnly());
    mapping.MapPadChant(1u << 4, true, false);
    EXPECT_EQ(mapping.MapPadChant(kBumpers, true, false), eChant);
    EXPECT_FALSE(mapping.PossessionOnly());
}

TEST(OddyseeChant, MappedPlaybackKeepsTheQualifierOnTheSharedPad)
{
    AO::Input().SetGameplayPad(eChant | eAOPossessionChant, 0);
    EXPECT_TRUE(AO::Input_IsChanting());
    EXPECT_TRUE(AO::Input_IsPossessionChant());
    AO::Input().SetGameplayPad(eChant, eChant | eAOPossessionChant);
    EXPECT_TRUE(AO::Input_IsChanting());
    EXPECT_FALSE(AO::Input_IsPossessionChant());
    AO::Input().SetGameplayPad(0, 0);
}

TEST(OddyseeChant, ReplayValidatesTheOptionAndMappedInput)
{
    const ScratchDir scratch;
    const auto chunk = scratch.SubPath("000000.jsonl");
#ifdef _WIN32
    constexpr auto executable = "relive_lib_tests.exe";
#else
    constexpr auto executable = "relive_lib_tests";
#endif

    auto load = [&](bool enabled, u32 recordedPreferences, u32 actions, bool killableBats = false) {
        constexpr auto state = "[0,0,0,0,0,0,0,0,0,0]";
        std::ofstream file(chunk, std::ios::binary);
        file << R"({"format":"relive-ao-controller-v2","session":"test","chunk":0,"first_step":0,)"
             << R"("start":"new_game","start_clock":0,"start_seed":0,"save_fingerprint":"","build":"test","mod":"",)"
             << "\"state\":" << state << ",\"preferences\":" << recordedPreferences << "}\n"
             << '[' << actions << ',' << state << ",0]\n"
             << R"({"next_step":1,"outcome":"checkpoint","state":)" << state << "}\n";
        file.close();
        EXPECT_TRUE(file);
        auto preferences = AO::ModPreferences::ForTestProfile(false);
        preferences.mSeparateChantControls = enabled;
        preferences.mBatsCanBeKilled = killableBats;
        AO::ControllerRecording replay(false, executable, "", preferences);
        return replay.LoadReplay(chunk, std::nullopt);
    };

    constexpr u32 separateChantPreference = 1u << 8;
    EXPECT_TRUE(load(false, 0, eChant));
    EXPECT_TRUE(load(true, separateChantPreference, eChant));
    EXPECT_TRUE(load(true, separateChantPreference, eChant | eAOPossessionChant));
    EXPECT_FALSE(load(true, separateChantPreference, eAOPossessionChant));
    EXPECT_FALSE(load(false, 0, eChant | eAOPossessionChant));
    EXPECT_FALSE(load(true, 0, eChant));

    constexpr u32 batsCanBeKilledPreference = 1u << 9;
    EXPECT_TRUE(load(false, batsCanBeKilledPreference, eChant, true));
    EXPECT_FALSE(load(false, batsCanBeKilledPreference, eChant));
    EXPECT_FALSE(load(false, 0, eChant, true));
}

} // namespace
