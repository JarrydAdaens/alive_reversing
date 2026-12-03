#pragma once

class IniFile;

namespace AO {

struct ModPreferences final
{
    bool mSacredStoneCheckpoints = true;
    bool mSpeechCommandHints = true;
    bool mMudokonRescueTracker = true;
    bool mControllerRumble = true;

    static ModPreferences FromIni(const IniFile& ini);
    void WriteTo(IniFile& ini) const;
};

} // namespace AO
