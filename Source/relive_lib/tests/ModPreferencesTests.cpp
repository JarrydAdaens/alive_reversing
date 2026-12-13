#include "../AliveLibAO/ModPreferences.hpp"
#include "DisplaySettings.hpp"
#include "GameType.hpp"
#include "IniFile.hpp"
#include "ResourceManagerWrapper.hpp"
#include "ScratchDir.hpp"
#include "data_conversion/file_system.hpp"

#include <gtest/gtest.h>

namespace {

void ExpectPreferences(const AO::ModPreferences& actual, const AO::ModPreferences& expected)
{
    EXPECT_EQ(actual.mSacredStoneCheckpoints, expected.mSacredStoneCheckpoints);
    EXPECT_EQ(actual.mSpeechCommandHints, expected.mSpeechCommandHints);
    EXPECT_EQ(actual.mMudokonRescueTracker, expected.mMudokonRescueTracker);
    EXPECT_EQ(actual.mControllerRumble, expected.mControllerRumble);
    EXPECT_EQ(actual.mInputRecording, expected.mInputRecording);
    EXPECT_EQ(actual.mMudokonSlap, expected.mMudokonSlap);
    EXPECT_EQ(actual.mSeparateChantControls, expected.mSeparateChantControls);
    EXPECT_EQ(actual.mBatsCanBeKilled, expected.mBatsCanBeKilled);
    EXPECT_EQ(actual.mSligBeatOnAbe, expected.mSligBeatOnAbe);
}

class OddyseeModPreferencesTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        SetGameType(GameType::eAo);
    }

    void TearDown() override
    {
        SetGameType(mPreviousGame);
    }

    ScratchDir mDir;
    ScopedCurrentDir mCurrentDir{mDir.Path()};
    FileSystem mFs;

private:
    const GameType mPreviousGame = GetGameType();
};

TEST_F(OddyseeModPreferencesTest, LegacySettingsDefaultToCapture)
{
    ASSERT_TRUE(IniFile::Parse("[Keyboard]\nrun = Left Shift\n").Save(mFs, "relive.ini"));

    ResourceManagerWrapper resources{mFs, ""};
    ExpectPreferences(resources.GetOddyseeModPreferences(), {true, true, true, true, true});
    EXPECT_FALSE(resources.LoadSettingsIni().FindSection("OddyseeMods"));
}

TEST_F(OddyseeModPreferencesTest, BatDamageDefaultsOn)
{
    EXPECT_TRUE(AO::ModPreferences::FromIni(IniFile::Parse("")).mBatsCanBeKilled);
    EXPECT_TRUE(AO::ModPreferences::FromIni(
        IniFile::Parse("[OddyseeMods]\nbats_can_be_killed = invalid\n")).mBatsCanBeKilled);
    EXPECT_FALSE(AO::ModPreferences::FromIni(
        IniFile::Parse("[OddyseeMods]\nbats_can_be_killed = false\n")).mBatsCanBeKilled);
}

TEST_F(OddyseeModPreferencesTest, ExplicitFalseSurvivesMissingAndInvalidKeys)
{
    ASSERT_TRUE(IniFile::Parse(
        "[OddyseeMods]\n"
        "sacred_stone_checkpoints = invalid\n"
        "speech_command_hints = false\n"
        "input_recording = false\n").Save(mFs, "relive.ini"));

    ResourceManagerWrapper resources{mFs, ""};
    ExpectPreferences(resources.GetOddyseeModPreferences(), {true, false, true, true, false});
}

TEST_F(OddyseeModPreferencesTest, OptInModsFollowTheEffectiveTestProfile)
{
    ASSERT_TRUE(IniFile::Parse(
        "[OddyseeMods]\nmudokon_slap = true\nseparate_chant_controls = true\nbats_can_be_killed = true\nslig_beat_on_abe = true\n").Save(mFs, "relive.ini"));
    const ResourceManagerWrapper vanilla{mFs, "", false};
    EXPECT_FALSE(vanilla.GetOddyseeModPreferences().mMudokonSlap);
    EXPECT_FALSE(vanilla.GetOddyseeModPreferences().mSeparateChantControls);
    EXPECT_FALSE(vanilla.GetOddyseeModPreferences().mBatsCanBeKilled);
    EXPECT_FALSE(vanilla.GetOddyseeModPreferences().mSligBeatOnAbe);

    ASSERT_TRUE(IniFile::Parse(
        "[OddyseeMods]\nmudokon_slap = false\nseparate_chant_controls = false\nbats_can_be_killed = false\nslig_beat_on_abe = false\n").Save(mFs, "relive.ini"));
    const ResourceManagerWrapper allMods{mFs, "", true};
    EXPECT_TRUE(allMods.GetOddyseeModPreferences().mMudokonSlap);
    EXPECT_TRUE(allMods.GetOddyseeModPreferences().mSeparateChantControls);
    EXPECT_TRUE(allMods.GetOddyseeModPreferences().mBatsCanBeKilled);
    EXPECT_TRUE(allMods.GetOddyseeModPreferences().mSligBeatOnAbe);
}

TEST_F(OddyseeModPreferencesTest, AllCombinationsRoundTripAcrossSessions)
{
    for (unsigned int mask = 0; mask < 512; ++mask)
    {
        SCOPED_TRACE(mask);
        const AO::ModPreferences preferences{
            (mask & 1u) != 0,
            (mask & 2u) != 0,
            (mask & 4u) != 0,
            (mask & 8u) != 0,
            (mask & 16u) != 0,
            (mask & 32u) != 0,
            (mask & 64u) != 0,
            (mask & 128u) != 0,
            (mask & 256u) != 0,
        };

        {
            ResourceManagerWrapper resources{mFs, ""};
            const auto& live = resources.GetOddyseeModPreferences();
            ASSERT_TRUE(resources.SaveOddyseeModPreferences(preferences));
            ExpectPreferences(live, preferences);
        }

        ResourceManagerWrapper restarted{mFs, ""};
        ExpectPreferences(restarted.GetOddyseeModPreferences(), preferences);
    }
}

TEST_F(OddyseeModPreferencesTest, ModInputAndDisplayWritesPreserveEachOthersKeys)
{
    ResourceManagerWrapper resources{mFs, ""};
    const AO::ModPreferences initial{false, false, true};
    ASSERT_TRUE(resources.SaveOddyseeModPreferences(initial));

    IniFile ini = resources.LoadSettingsIni();
    DisplaySettings display;
    display.mFullscreen = true;
    display.WriteTo(ini);
    // Same update used by Input_SaveSettingsIni_Common.
    ini.ReplaceSection({"Keyboard", {{"run", "R"}}});
    ini.SetValue("OddyseeMods", "future_key", "keep");
    ini.SetValue("Sound", "volume", "42");
    ASSERT_TRUE(resources.SaveSettingsIni(ini));

    ExpectPreferences(AO::ModPreferences::FromIni(resources.LoadSettingsIni()), initial);

    auto edited = resources.GetOddyseeModPreferences();
    edited.mMudokonRescueTracker = false;
    ASSERT_TRUE(resources.SaveOddyseeModPreferences(edited));

    const IniFile saved = resources.LoadSettingsIni();
    ExpectPreferences(AO::ModPreferences::FromIni(saved), {false, false, false});
    EXPECT_EQ(saved.GetValue("OddyseeMods", "future_key"), "keep");
    EXPECT_EQ(saved.GetValue("Keyboard", "run"), "R");
    EXPECT_EQ(saved.GetValue("Sound", "volume"), "42");
    EXPECT_EQ(DisplaySettings::FromIni(saved), display);
}

TEST_F(OddyseeModPreferencesTest, FailedSaveLeavesLivePreferencesIntact)
{
    ResourceManagerWrapper resources{mFs, ""};
    ASSERT_TRUE(std::filesystem::create_directory(mDir.SubPath("relive.ini")));
    auto edited = resources.GetOddyseeModPreferences();
    edited.mSeparateChantControls = true;
    edited.mBatsCanBeKilled = false;
    edited.mSligBeatOnAbe = false;
    EXPECT_FALSE(resources.SaveOddyseeModPreferences(edited));
    ExpectPreferences(resources.GetOddyseeModPreferences(), {true, true, true});
}

TEST_F(OddyseeModPreferencesTest, ExoddusLeavesOddyseePreferencesAlone)
{
    SetGameType(GameType::eAe);
    const std::string original = "[OddyseeMods]\nspeech_command_hints = false\n";
    ASSERT_TRUE(IniFile::Parse(original).Save(mFs, "relive.ini"));

    ResourceManagerWrapper resources{mFs, ""};
    ExpectPreferences(resources.GetOddyseeModPreferences(), {true, true, true});
    EXPECT_FALSE(resources.SaveOddyseeModPreferences({false, false, false}));
    EXPECT_EQ(resources.LoadSettingsIniText(), original);
}

} // namespace
