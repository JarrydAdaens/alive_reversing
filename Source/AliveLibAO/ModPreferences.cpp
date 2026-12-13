#include "stdafx.h"
#include "ModPreferences.hpp"
#include "IniFile.hpp"

namespace AO {

namespace {
struct Preference
{
    const char* key;
    bool ModPreferences::* field;
};

constexpr Preference kPreferences[] = {
    {"sacred_stone_checkpoints", &ModPreferences::mSacredStoneCheckpoints},
    {"speech_command_hints", &ModPreferences::mSpeechCommandHints},
    {"mudokon_rescue_tracker", &ModPreferences::mMudokonRescueTracker},
    {"controller_rumble", &ModPreferences::mControllerRumble},
    {"mudokon_slap", &ModPreferences::mMudokonSlap},
    {"separate_chant_controls", &ModPreferences::mSeparateChantControls},
    {"bats_can_be_killed", &ModPreferences::mBatsCanBeKilled},
    {"slig_beat_on_abe", &ModPreferences::mSligBeatOnAbe},
};
} // namespace

ModPreferences ModPreferences::ForTestProfile(bool enabled)
{
    ModPreferences preferences;
    for (const auto& preference : kPreferences)
    {
        preferences.*preference.field = enabled;
    }
    preferences.mInputRecording = false;
    return preferences;
}

ModPreferences ModPreferences::FromIni(const IniFile& ini)
{
    ModPreferences preferences;
    for (const auto& preference : kPreferences)
    {
        auto& setting = preferences.*preference.field;
        setting = ini.GetBool(kIniSection, preference.key).value_or(setting);
    }
    preferences.mInputRecording = ini.GetBool(kIniSection, "input_recording").value_or(preferences.mInputRecording);
    return preferences;
}

void ModPreferences::WriteTo(IniFile& ini) const
{
    for (const auto& preference : kPreferences)
    {
        ini.SetBool(kIniSection, preference.key, this->*preference.field);
    }
    ini.SetBool(kIniSection, "input_recording", mInputRecording);
}

} // namespace AO
