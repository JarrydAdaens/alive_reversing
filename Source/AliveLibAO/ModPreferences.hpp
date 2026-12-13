#pragma once

class IniFile;

namespace AO {

struct ModPreferences final
{
    bool mSacredStoneCheckpoints = true;
    bool mSpeechCommandHints = true;
    bool mMudokonRescueTracker = true;
    bool mControllerRumble = true;
    bool mInputRecording = true;
    bool mMudokonSlap = false;
    bool mSeparateChantControls = false;
    bool mBatsCanBeKilled = true;
    bool mSligBeatOnAbe = true;

    static constexpr const char* kIniSection = "OddyseeMods";
    static ModPreferences ForTestProfile(bool enabled);
    static ModPreferences FromIni(const IniFile& ini);
    void WriteTo(IniFile& ini) const;
};

} // namespace AO
