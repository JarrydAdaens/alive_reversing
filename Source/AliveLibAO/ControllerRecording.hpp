#pragma once

#include "../relive_lib/Types.hpp"
#include <array>
#include <filesystem>
#include <fstream>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

class BaseMap;

namespace AO {

struct ModPreferences;

class ControllerRecording final
{
public:
    enum class Start { NewGame, NamedSave, QuikLoad, RestartPath, LevelSelect };
    enum class Outcome { Checkpoint, Death, Ending };

    ControllerRecording(bool allowCapture, const char* executable, std::string mod, const ModPreferences& preferences);
    void SetPreferences(const ModPreferences& preferences);
    bool LoadReplay(const std::string& file, const std::optional<std::string>& save);
    bool ShouldStartReplay(Start start) const;
    void PrepareStart(Start start, std::string_view saveData = {});
    bool BeginFrame(const BaseMap& map);
    void EndFrame(const BaseMap& map);
    void MarkOutcome(Outcome outcome);
    void Discard(const char* reason);
    void Crash(const char* diagnostic);
    void SuspendInput() { mResumeInput = true; }
    void FailReplay(const char* reason);
    bool IsRecording() const { return !mSession.empty(); }
    bool WantsNamedSaveIdentity() const { return mCapture || mReplay; }
    bool IsReplaying() const { return mReplay; }
    bool ReplayDone() const { return mReplayDone; }
    bool ReplayPassed() const { return mReplayPassed; }
    bool UsesLegacySlapInput() const { return mLegacySlapInput && mReplayStarted && !mReplayDone; }
    bool UsesLegacySlapReaction() const { return mLegacySlapReaction && mReplayStarted && !mReplayDone; }
    bool UsesLegacySlapImpact() const { return mLegacySlapImpact && mReplayStarted && !mReplayDone; }
    std::optional<bool> ReplaySligBeatOnAbe() const;

private:
    using State = std::array<s64, 10>;
    struct Frame
    {
        u32 mActions = 0;
        std::optional<u8> mRandomSeed;
        State mBefore{};
        std::optional<Outcome> mOutcome;
        State mAfter{};
    };

    static State Observe(const BaseMap& map);
    bool OpenChunk(const State& state);
    bool CloseChunk(const char* outcome, const State& state, bool discard, bool crash = false,
        const char* diagnostic = nullptr);
    void StopCapture(const char* reason);

    bool mAllowCapture;
    bool mCapture = false;
    std::string mExecutable;
    std::string mBuild;
    std::string mMod;
    u32 mPreferences = 0;
    std::filesystem::path mSession;
    std::filesystem::path mPending;
    std::ofstream mOutput;
    Start mStart = Start::NewGame;
    std::string mSaveFingerprint;
    u32 mStartClock = 0;
    u8 mStartSeed = 0;
    u32 mChunk = 0;
    std::size_t mStep = 0;
    bool mFrameOpen = false;
    bool mResumeInput = false;
    u32 mPreviousGameplay = 0;
    std::optional<Outcome> mOutcome;

    bool mReplay = false;
    bool mReplayStarted = false;
    bool mReplayDone = false;
    bool mReplayPassed = false;
    bool mLegacySlapInput = false;
    bool mLegacySlapReaction = false;
    bool mLegacySlapImpact = false;
    bool mReportedLegacyRescueTiming = false;
    bool mReplaySligBeatOnAbe = false;
    std::vector<Frame> mReplayFrames;
};

} // namespace AO
