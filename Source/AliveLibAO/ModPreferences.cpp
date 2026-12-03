#include "stdafx.h"
#include "ModPreferences.hpp"
#include "IniFile.hpp"

namespace AO {

namespace {
constexpr const char* kSection = "OddyseeMods";
constexpr const char* kSacredStoneCheckpoints = "sacred_stone_checkpoints";
constexpr const char* kSpeechCommandHints = "speech_command_hints";
constexpr const char* kMudokonRescueTracker = "mudokon_rescue_tracker";
constexpr const char* kControllerRumble = "controller_rumble";
} // namespace

ModPreferences ModPreferences::FromIni(const IniFile& ini)
{
    ModPreferences preferences;
    preferences.mSacredStoneCheckpoints = ini.GetBool(kSection, kSacredStoneCheckpoints).value_or(preferences.mSacredStoneCheckpoints);
    preferences.mSpeechCommandHints = ini.GetBool(kSection, kSpeechCommandHints).value_or(preferences.mSpeechCommandHints);
    preferences.mMudokonRescueTracker = ini.GetBool(kSection, kMudokonRescueTracker).value_or(preferences.mMudokonRescueTracker);
    preferences.mControllerRumble = ini.GetBool(kSection, kControllerRumble).value_or(preferences.mControllerRumble);
    return preferences;
}

void ModPreferences::WriteTo(IniFile& ini) const
{
    ini.SetBool(kSection, kSacredStoneCheckpoints, mSacredStoneCheckpoints);
    ini.SetBool(kSection, kSpeechCommandHints, mSpeechCommandHints);
    ini.SetBool(kSection, kMudokonRescueTracker, mMudokonRescueTracker);
    ini.SetBool(kSection, kControllerRumble, mControllerRumble);
}

} // namespace AO
