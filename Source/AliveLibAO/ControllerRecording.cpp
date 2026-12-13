#include "stdafx_ao.h"
#include "ControllerRecording.hpp"
#include "Abe.hpp"
#include "DDCheat.hpp"
#include "Input.hpp"
#include "ModPreferences.hpp"
#include "../AliveLibAE/Input.hpp"
#include "../relive_lib/Engine.hpp"
#include "../relive_lib/BaseMap.hpp"
#include "nlohmann/json.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <random>
#include <sstream>
#include <stdexcept>

extern u8 sRandomSeed;

namespace AO {
namespace {

using Json = nlohmann::json;

// Shared input bits, before Oddysee translates them to its PSX-style pad.
// Start, Back, Confirm, cheat bindings and other menu actions are excluded.
constexpr u32 kGameplayActions = ((1u << 19) - 1u) | ::eLeftGameSpeak | ::eRightGameSpeak | ::eAOPossessionChant;
constexpr char kLegacyFormat[] = "relive-ao-controller-v1";
constexpr char kFormat[] = "relive-ao-controller-v2";
constexpr u32 kActionOnlySlap = 1u << 4;
constexpr u32 kRunActionSlap = 1u << 5;
constexpr u32 kSlapKnockdown = 1u << 6;
constexpr u32 kSlapImpactAndDamage = 1u << 7;
constexpr u32 kSeparateChantControls = 1u << 8;
constexpr u32 kBatsCanBeKilled = 1u << 9;
constexpr u32 kSligBeatOnAbe = 1u << 10;
constexpr std::size_t kMaxReplayFrames = 2'000'000;
constexpr u32 kMaxChunks = 10'000;
constexpr std::size_t kAbeMotionIndex = 7;
constexpr std::size_t kRescuedMudokonsIndex = 8;

bool IsChantOrIdle(s64 motion)
{
    return motion == static_cast<s64>(eAbeMotions::Motion_150_Chant)
        || motion == static_cast<s64>(eAbeMotions::Motion_151_ChantEnd)
        || motion == static_cast<s64>(eAbeMotions::Motion_0_Idle);
}

void LogStateDifference(const std::array<s64, 10>& expected, const std::array<s64, 10>& observed)
{
    static constexpr std::array<const char*, 10> fields = {
        "level", "path", "camera", "world frame", "Abe X", "Abe Y", "Abe health", "Abe motion",
        "rescued Mudokons", "killed Mudokons",
    };
    for (std::size_t index = 0; index < fields.size(); ++index)
    {
        if (observed[index] != expected[index])
        {
            LOG_ERROR("AO controller replay %s: expected %lld, observed %lld", fields[index],
                static_cast<long long>(expected[index]), static_cast<long long>(observed[index]));
        }
    }
}

const char* StartName(ControllerRecording::Start start)
{
    switch (start)
    {
        case ControllerRecording::Start::NewGame: return "new_game";
        case ControllerRecording::Start::NamedSave: return "named_save";
        case ControllerRecording::Start::QuikLoad: return "quikload";
        case ControllerRecording::Start::RestartPath: return "restart_path";
        case ControllerRecording::Start::LevelSelect: return "level_select";
    }
    return "";
}

const char* OutcomeName(ControllerRecording::Outcome outcome)
{
    switch (outcome)
    {
        case ControllerRecording::Outcome::Checkpoint: return "checkpoint";
        case ControllerRecording::Outcome::Death: return "death";
        case ControllerRecording::Outcome::Ending: return "ending";
    }
    return "";
}

std::string ChunkName(u32 index)
{
    std::ostringstream name;
    name << std::setfill('0') << std::setw(6) << index << ".jsonl";
    return name.str();
}

std::string SessionName()
{
    // Engine object IDs repeat in independent processes. Recording directories
    // must also be distinct across relaunches and overlapping game instances.
    std::random_device random;
    std::ostringstream name;
    name << std::hex << random() << '-' << random() << '-' << random() << '-' << random();
    return name.str();
}

u64 AddFingerprint(u64 hash, std::string_view data)
{
    for (const unsigned char byte : data)
    {
        hash = (hash ^ byte) * 1099511628211ull;
    }
    return hash;
}

std::string BuildFingerprint(const char* executable)
{
    const char* base = SDL_GetBasePath();
    const auto name = std::filesystem::u8path(executable).filename();
    const auto path = base ? std::filesystem::u8path(base) / name : std::filesystem::u8path(executable);
    std::ifstream input(path, std::ios::binary);
    std::array<char, 16384> buffer{};
    u64 hash = 14695981039346656037ull;
    while (input.read(buffer.data(), buffer.size()) || input.gcount() != 0)
    {
        hash = AddFingerprint(hash, {buffer.data(), static_cast<std::size_t>(input.gcount())});
    }
    return input.eof() && !input.bad() ? std::to_string(hash) : std::string{};
}

void Require(bool condition, const char* message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

Json ReadRecord(std::istream& input)
{
    std::string line;
    // Bounded line reads also reject a torn final record and legacy binary input.
    for (char next; input.get(next) && line.size() < 8192; )
    {
        if (next == '\n')
        {
            return Json::parse(line);
        }
        line.push_back(next);
    }
    throw std::runtime_error("incomplete or oversized record");
}

template <class T>
T ReadUnsigned(const Json& value)
{
    Require(value.is_number_unsigned() && value.get<u64>() <= std::numeric_limits<T>::max(),
        "invalid unsigned field in controller recording");
    return value.get<T>();
}

} // namespace

ControllerRecording::ControllerRecording(bool allowCapture, const char* executable, std::string mod, const ModPreferences& preferences)
    : mAllowCapture(allowCapture)
    , mExecutable(executable)
    , mMod(std::move(mod))
{
    SetPreferences(preferences);
}

void ControllerRecording::SetPreferences(const ModPreferences& prefs)
{
    mPreferences = (prefs.mSacredStoneCheckpoints ? 1u : 0u)
        | (prefs.mSpeechCommandHints ? 2u : 0u)
        | (prefs.mMudokonRescueTracker ? 4u : 0u)
        | (prefs.mControllerRumble ? 8u : 0u)
        | (prefs.mMudokonSlap ? (kRunActionSlap | kSlapKnockdown | kSlapImpactAndDamage) : 0u)
        | (prefs.mSeparateChantControls ? kSeparateChantControls : 0u)
        | (prefs.mBatsCanBeKilled ? kBatsCanBeKilled : 0u)
        | (prefs.mSligBeatOnAbe ? kSligBeatOnAbe : 0u);
    const bool capture = mAllowCapture && prefs.mInputRecording;
    if (capture != mCapture)
    {
        if (!capture)
            Discard("recording_disabled");
        mCapture = capture;
        Input_SetControllerSampling(capture);
    }
}

bool ControllerRecording::LoadReplay(const std::string& file, const std::optional<std::string>& save)
{
    mReplay = true;
    mBuild = BuildFingerprint(mExecutable.c_str());
    try
    {
        const auto path = std::filesystem::u8path(file);
        const auto filename = path.filename().u8string();
        Require(filename.size() == 12 && filename.substr(6) == ".jsonl"
            && filename.substr(0, 6).find_first_not_of("0123456789") == std::string::npos,
            "select a sealed numbered .jsonl chunk");
        const auto lastChunk = static_cast<u32>(std::stoul(filename.substr(0, 6)));
        Require(lastChunk < kMaxChunks, "chunk index exceeds replay limit");
        const auto readState = [](const Json& value) {
            Require(value.is_array() && value.size() == State{}.size()
                && std::all_of(value.begin(), value.end(), [](const Json& number) {
                    return number.is_number_integer() && (!number.is_number_unsigned()
                        || number.get<u64>() <= static_cast<u64>(std::numeric_limits<s64>::max()));
                }), "invalid gameplay state");
            return value.get<State>();
        };
        // Beat uses the recording's setting. Earlier recordings have this bit clear.
        const u32 expectedPreferences = mPreferences & ~kSligBeatOnAbe;
        const u32 knockdownPreferences = expectedPreferences & ~kSlapImpactAndDamage;
        const u32 flinchPreferences = knockdownPreferences & ~kSlapKnockdown;
        const u32 actionOnlyPreferences = (flinchPreferences & kRunActionSlap)
            ? (flinchPreferences & ~kRunActionSlap) | kActionOnlySlap
            : flinchPreferences;
        Json provenance;
        for (u32 chunk = 0; chunk <= lastChunk; ++chunk)
        {
            const auto chunkPath = path.parent_path() / ChunkName(chunk);
            Require(std::filesystem::is_regular_file(chunkPath), "missing controller recording chunk");
            std::ifstream input(chunkPath, std::ios::binary);
            auto header = ReadRecord(input);
            Require(header.is_object() && header.size() == 12, "invalid controller recording header");
            const bool hasFrameSeed = header.at("format") == kFormat;
            const u32 preferences = ReadUnsigned<u32>(header.at("preferences"));
            const u32 matchingPreferences = preferences & ~kSligBeatOnAbe;
            Require((hasFrameSeed || header.at("format") == kLegacyFormat)
                && header.at("build").is_string() && !mBuild.empty() && header.at("mod") == mMod
                && (matchingPreferences == expectedPreferences || matchingPreferences == knockdownPreferences
                    || matchingPreferences == flinchPreferences || matchingPreferences == actionOnlyPreferences)
                && ReadUnsigned<u32>(header.at("chunk")) == chunk
                && ReadUnsigned<std::size_t>(header.at("first_step")) == mReplayFrames.size(),
                "invalid header or different mod or preferences");
            const auto origin = header.at("start");
            Require(origin == "new_game" || origin == "named_save",
                "this start needs a recreated gameplay fixture");
            const auto chunkFirst = mReplayFrames.size();
            const auto initialState = readState(header.at("state"));
            header.erase("state");
            header.erase("chunk");
            header.erase("first_step");
            if (chunk == 0)
            {
                provenance = header;
                mReplaySligBeatOnAbe = (preferences & kSligBeatOnAbe) != 0;
                mLegacySlapInput = (preferences & kActionOnlySlap) != 0;
                mLegacySlapReaction = (preferences & kRunActionSlap) != 0
                    ? (preferences & kSlapKnockdown) == 0
                    : mLegacySlapInput;
                mLegacySlapImpact = (preferences & kSlapImpactAndDamage) == 0;
                if (header.at("build") != mBuild)
                {
                    LOG_INFO("AO controller replay on a different executable (%s)", mBuild.c_str());
                }
                mStart = origin == "new_game" ? Start::NewGame : Start::NamedSave;
                Require((mStart == Start::NamedSave) == save.has_value(),
                    "named-save replay requires the staged save name");
                mStartClock = ReadUnsigned<u32>(header.at("start_clock"));
                mStartSeed = ReadUnsigned<u8>(header.at("start_seed"));
                mSaveFingerprint = header.at("save_fingerprint").get<std::string>();
            }
            Require(header == provenance, "controller recording chunks have different origins");

            auto row = ReadRecord(input);
            while (row.is_array())
            {
                Require(row.size() == (hasFrameSeed ? 3 : 2) && mReplayFrames.size() < kMaxReplayFrames,
                    "invalid controller frame");
                const auto state = readState(row[1]);
                if (mReplayFrames.size() == chunkFirst)
                {
                    Require(state == initialState, "chunk start state mismatch");
                }
                const u32 actions = ReadUnsigned<u32>(row[0]);
                Require((actions & ~kGameplayActions) == 0, "record contains a non-gameplay input bit");
                Require(!(actions & ::eAOPossessionChant)
                        || ((actions & ::eChant) && (preferences & kSeparateChantControls)),
                    "possession chant requires chant input and Separate Chant Controls");
                Frame frame;
                frame.mActions = actions;
                if (hasFrameSeed)
                {
                    frame.mRandomSeed = ReadUnsigned<u8>(row[2]);
                }
                frame.mBefore = state;
                mReplayFrames.push_back(frame);
                row = ReadRecord(input);
            }
            Require(mReplayFrames.size() > chunkFirst && row.is_object() && row.size() == 3
                && ReadUnsigned<std::size_t>(row.at("next_step")) == mReplayFrames.size()
                && input.peek() == std::char_traits<char>::eof(), "invalid controller chunk footer");
            const auto outcome = row.at("outcome");
            auto& last = mReplayFrames.back();
            if (outcome == "checkpoint")
                last.mOutcome = Outcome::Checkpoint;
            else if (outcome == "death")
                last.mOutcome = Outcome::Death;
            else if (outcome == "ending" && chunk == lastChunk)
                last.mOutcome = Outcome::Ending;
            else
                Require(false, "select a completed checkpoint, death or ending chunk");
            last.mAfter = readState(row.at("state"));
        }
        return true;
    }
    catch (const std::exception& error)
    {
        FailReplay(error.what());
        return false;
    }
}

std::optional<bool> ControllerRecording::ReplaySligBeatOnAbe() const
{
    if (mReplayStarted && !mReplayDone)
    {
        return mReplaySligBeatOnAbe;
    }
    return std::nullopt;
}

bool ControllerRecording::ShouldStartReplay(Start start) const
{
    return mReplay && !mReplayDone && !mReplayStarted && mStart == start;
}

void ControllerRecording::PrepareStart(Start start, std::string_view saveData)
{
    const auto fingerprint = [saveData] {
        return saveData.empty() ? std::string{} : std::to_string(AddFingerprint(14695981039346656037ull, saveData));
    };
    if (ShouldStartReplay(start))
    {
        if (mSaveFingerprint != fingerprint())
        {
            FailReplay("the staged named save differs from the recorded start");
            return;
        }
        sGnFrame = mStartClock;
        sRandomSeed = mStartSeed;
        mReplayStarted = true;
    }
    else if (mCapture)
    {
        if (mBuild.empty())
            mBuild = BuildFingerprint(mExecutable.c_str());
        if (mBuild.empty())
        {
            StopCapture("could not fingerprint the executable");
            return;
        }
        Discard(StartName(start));
        const auto session = std::filesystem::path("ao-input-recordings") / SessionName();
        std::error_code error;
        if (!std::filesystem::create_directories(session / "recovery", error))
        {
            StopCapture("could not create a recording directory");
            return;
        }
        mSession = session;
        mStart = start;
        mSaveFingerprint = fingerprint();
        mStartSeed = sRandomSeed;
        mStartClock = sGnFrame;
        mResumeInput = true;
        mPreviousGameplay = 0;
        mChunk = 0;
        mStep = 0;
    }
}

ControllerRecording::State ControllerRecording::Observe(const BaseMap& map)
{
    return {static_cast<s64>(map.mCurrentLevel), map.mCurrentPath, map.mCurrentCamera,
        sGnFrame, gAbe ? gAbe->mXPos.fpValue : 0, gAbe ? gAbe->mYPos.fpValue : 0,
        gAbe ? gAbe->mHealth.fpValue : 0, gAbe ? static_cast<s64>(gAbe->mCurrentMotion) : -1,
        gRescuedMudokons, gKilledMudokons};
}

bool ControllerRecording::OpenChunk(const State& state)
{
    mPending = mSession / "recovery" / (ChunkName(mChunk) + ".pending");
    mOutput.open(mPending, std::ios::binary | std::ios::trunc);
    const Json header = {
        {"format", kFormat}, {"session", mSession.filename().u8string()}, {"chunk", mChunk},
        {"first_step", mStep}, {"start", StartName(mStart)}, {"start_clock", mStartClock},
        {"start_seed", mStartSeed}, {"save_fingerprint", mSaveFingerprint}, {"state", state},
        {"build", mBuild}, {"mod", mMod}, {"preferences", mPreferences},
    };
    mOutput << header.dump() << std::endl;
    return static_cast<bool>(mOutput);
}

bool ControllerRecording::BeginFrame(const BaseMap& map)
{
    if (mReplay && mReplayStarted)
    {
        if (mReplayDone || mStep >= mReplayFrames.size())
            return false;
        const auto& frame = mReplayFrames[mStep];
        const auto observed = Observe(map);
        if (observed != frame.mBefore)
        {
            // V1 has no per-step random state. Allow rescue timing to vary,
            // then verify the totals at each sealed outcome.
            auto comparable = observed;
            if (!frame.mRandomSeed)
            {
                comparable[kRescuedMudokonsIndex] = frame.mBefore[kRescuedMudokonsIndex];
                // Portal closure releases Abe's chant pose after the last
                // Mudokon escapes. A shifted rescue can shift this stationary
                // animation without changing where Abe is or what action ran.
                if (mReportedLegacyRescueTiming
                    && IsChantOrIdle(observed[kAbeMotionIndex]) && IsChantOrIdle(frame.mBefore[kAbeMotionIndex]))
                {
                    comparable[kAbeMotionIndex] = frame.mBefore[kAbeMotionIndex];
                }
            }
            if (comparable != frame.mBefore)
            {
                LogStateDifference(frame.mBefore, observed);
                FailReplay("game state diverged before applying controller actions");
                return false;
            }
            if (!mReportedLegacyRescueTiming)
            {
                LOG_INFO("AO controller replay v1 rescue timing differs at step %llu. Checking totals at each outcome.",
                    static_cast<unsigned long long>(mStep));
                mReportedLegacyRescueTiming = true;
            }
        }
        if (frame.mRandomSeed)
        {
            // Modal and presentation work can consume randomness between
            // gameplay steps. Use the seed captured just before simulation.
            sRandomSeed = *frame.mRandomSeed;
        }
        Input().SetGameplayPad(frame.mActions, mPreviousGameplay);
        mPreviousGameplay = frame.mActions;
        mFrameOpen = true;
    }
    else if (IsRecording())
    {
        const auto state = Observe(map);
        if (!mOutput.is_open() && !OpenChunk(state))
        {
            StopCapture("could not open the controller chunk");
            return true;
        }
        const u32 actions = Input_ControllerActions() & kGameplayActions;
        mOutput << Json::array({actions, state, sRandomSeed}).dump() << std::endl;
        if (!mOutput)
        {
            StopCapture("could not write a controller frame");
            return true;
        }

        // A modal polls the pad independently. Work out edges from the previous
        // gameplay step when we return, keeping the menu bits on the live pad.
        const auto& livePad = ::Input().mPads[0];
        const u32 current = livePad.mRawInput;
        if (mResumeInput)
        {
            const u32 previous = (livePad.mPreviousInput & ~kGameplayActions) | mPreviousGameplay;
            Input().SetGameplayPad(current, previous);
            mResumeInput = false;
        }
        mPreviousGameplay = current & kGameplayActions;
        mFrameOpen = true;
    }
    return true;
}

void ControllerRecording::EndFrame(const BaseMap& map)
{
    if (!mFrameOpen)
        return;

    mFrameOpen = false;
    ++mStep;
    if (mReplay)
    {
        const auto& frame = mReplayFrames[mStep - 1];
        if (mOutcome != frame.mOutcome)
        {
            LOG_ERROR("AO controller replay outcome: expected %s, observed %s",
                frame.mOutcome ? OutcomeName(*frame.mOutcome) : "none", mOutcome ? OutcomeName(*mOutcome) : "none");
            FailReplay("gameplay outcome diverged");
        }
        else if (mOutcome)
        {
            const auto observed = Observe(map);
            if (observed != frame.mAfter)
            {
                LogStateDifference(frame.mAfter, observed);
                FailReplay("game state diverged at the recorded outcome");
            }
            else
            {
                LOG_INFO("AO controller replay verified %s at step %llu, rescued=%d killed=%d",
                    OutcomeName(*mOutcome), static_cast<unsigned long long>(mStep), gRescuedMudokons, gKilledMudokons);
            }
        }
        if (!mReplayDone && mStep == mReplayFrames.size())
        {
            mReplayDone = true;
            mReplayPassed = true;
            LOG_INFO("AO controller replay PASS (%llu gameplay steps)", static_cast<unsigned long long>(mStep));
        }
    }
    else if (mOutcome)
    {
        if (!CloseChunk(OutcomeName(*mOutcome), Observe(map), false))
        {
            StopCapture("could not seal the controller chunk");
        }
        else if (*mOutcome == Outcome::Ending)
        {
            mSession.clear();
        }
        else
        {
            ++mChunk;
            if (mChunk == kMaxChunks)
                StopCapture("controller chunk limit reached");
        }
    }
    mOutcome.reset();
}

void ControllerRecording::MarkOutcome(Outcome outcome)
{
    if (mFrameOpen)
    {
        mOutcome = outcome;
    }
}

bool ControllerRecording::CloseChunk(const char* outcome, const State& state, bool discard, bool crash,
    const char* diagnostic)
{
    if (!mOutput.is_open())
        return true;

    Json footer{{"outcome", outcome}, {"next_step", mStep}, {"state", state}};
    if (diagnostic)
        footer["diagnostic"] = diagnostic;
    mOutput << footer.dump() << std::endl;
    mOutput.close();
    if (!mOutput)
        return false;

    std::error_code error;
    if (discard)
        std::filesystem::remove(mPending, error);
    else if (crash)
        std::filesystem::rename(mPending, mSession / "recovery" / (ChunkName(mChunk) + ".crash"), error);
    else
        std::filesystem::rename(mPending, mSession / ChunkName(mChunk), error);
    return !error;
}

void ControllerRecording::Discard(const char* reason)
{
    if (!IsRecording())
        return;

    if (mOutput.is_open())
    {
        // Retain the disposition even after removing the discarded input stream.
        const auto recordedSteps = mStep + (mFrameOpen ? 1 : 0);
        std::ofstream journal(mSession / "transitions.jsonl", std::ios::binary | std::ios::app);
        journal << Json{{"outcome", reason}, {"chunk", mChunk}, {"next_step", recordedSteps}}.dump() << std::endl;
        if (!journal)
        {
            LOG_ERROR("Could not journal the discarded AO controller chunk");
        }
        mStep = recordedSteps;
        if (!CloseChunk(reason, {}, true))
        {
            StopCapture("could not discard the active controller chunk");
        }
    }
    mFrameOpen = false;
    mOutcome.reset();
    mSession.clear();
}

void ControllerRecording::Crash(const char* diagnostic)
{
    if (IsRecording())
    {
        // The active frame was flushed before objects ran. Keep it with the
        // recoverable prefix even if the fatal error cut that frame short.
        mStep += mFrameOpen ? 1 : 0;
        CloseChunk("engine_fatal", {}, false, true, diagnostic);
        mSession.clear();
    }
}

void ControllerRecording::StopCapture(const char* reason)
{
    LOG_ERROR("AO controller capture stopped: %s", reason);
    if (mOutput.is_open())
        mOutput.close();
    mSession.clear();
    mFrameOpen = false;
    mCapture = false;
    Input_SetControllerSampling(false);
}

void ControllerRecording::FailReplay(const char* reason)
{
    LOG_ERROR("AO controller replay FAIL at step %llu: %s", static_cast<unsigned long long>(mStep), reason);
    mReplayDone = true;
    mReplayPassed = false;
}

} // namespace AO
