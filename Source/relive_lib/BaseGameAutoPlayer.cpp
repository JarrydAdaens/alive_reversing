#include "BaseGameAutoPlayer.hpp"
#include "Sys.hpp"
#include "CommandLineOptions.hpp"
#include <FatalError.hpp>
#include <cstdlib>

constexpr u32 kLegacyVersion = 0x1997 + 3;
constexpr u32 kHarnessVersion = 0x1997 + 4;
constexpr u32 kAllModsFlag = 1;
constexpr u32 kFixtureFlag = 2;

void BaseRecorder::Init(FileSystem& fs, const char* pFileName, bool autoFlushFile, std::optional<u32> harnessFlags)
{
    LOG_INFO("Recording to %s auto flush= %s", pFileName, (autoFlushFile ? "yes" : "no"));
    mFile = fs.OpenFile(pFileName, "wb", autoFlushFile);
    if (!mFile.GetFile())
    {
        ALIVE_FATAL("Can't open recording file %s for writing", pFileName);
    }

    // Write header
    mFile.Write(harnessFlags ? kHarnessVersion : kLegacyVersion);
    if (harnessFlags)
    {
        mFile.Write(*harnessFlags);
    }
}

void BaseRecorder::SaveInput(const Pads& data)
{
    mFile.Write(RecordTypes::InputType);
    mFile.Write(data);
}

void BaseRecorder::SaveRng(s32 rng)
{
    mFile.Write(RecordTypes::Rng);
    mFile.Write(rng);
}

void BaseRecorder::SaveTicks(u32 ticks)
{
    mFile.Write(RecordTypes::SysTicks);
    mFile.Write(ticks);
}

void BaseRecorder::SaveSyncPoint(u32 syncPointId)
{
    mFile.Write(RecordTypes::SyncPoint);
    mFile.Write(syncPointId);
}

void BaseRecorder::SaveEvent(const RecordedEvent& event)
{
    mFile.Write(RecordTypes::EventPoint);
    mFile.Write(event.mType);
    mFile.Write(event.mData);
}

void BaseRecorder::SaveBuffer(const std::vector<u8>& buffer)
{
    mFile.Write(RecordTypes::Buffer);
    const u32 len = static_cast<u32>(buffer.size());
    mFile.Write(len);
    if (len > 0)
    {
        mFile.Write(buffer);
    }
}

void BaseRecorder::SaveReplayState(const RecordedReplayState& state)
{
    mFile.Write(RecordTypes::ReplayState);
    mFile.Write(state);
}

void BaseRecorder::FinishReplay()
{
    if (!mFile.Write(RecordTypes::ReplayEnd) || std::fflush(mFile.GetFile()) != 0)
    {
        LOG_ERROR("Writing the replay terminator failed");
        std::exit(EXIT_FAILURE);
    }
    mFile.Close();
}

void BasePlayer::Init(FileSystem& fs, const char* pFileName, std::optional<u32> harnessFlags)
{
    LOG_INFO("Playing from %s", pFileName);
    mHarnessReplay = harnessFlags.has_value();
    mFile = fs.OpenFile(pFileName, "rb");
    if (!mFile.GetFile())
    {
        ReplayError("could not open the playback file");
    }

    u32 readVersion = 0;
    if (!mFile.Read(readVersion))
    {
        ReplayError("missing recording format version");
    }
    if (readVersion == kLegacyVersion && !(harnessFlags.value_or(0) & kFixtureFlag))
    {
        mHarnessReplay = false;
        return;
    }
    if (readVersion != kHarnessVersion || !mHarnessReplay)
    {
        LOG_ERROR("Recording file version %u, expected %u", readVersion, mHarnessReplay ? kHarnessVersion : kLegacyVersion);
        ReplayError("recording format does not match this session");
    }

    u32 flags = 0;
    if (mHarnessReplay && (!mFile.Read(flags) || flags != *harnessFlags))
    {
        ReplayError("recording profile or fixture start does not match this session");
    }
}

[[noreturn]] void BasePlayer::ReplayError(const char* reason)
{
    if (mHarnessReplay)
    {
        LOG_ERROR("AO replay divergence step=%llu byte=%u: %s", static_cast<unsigned long long>(mReplayStep),
                  mFile.GetFile() ? mFile.Pos() : 0, reason);
        std::exit(EXIT_FAILURE);
    }
    ALIVE_FATAL("%s", reason);
}

Pads BasePlayer::ReadInput()
{
    ValidateNextTypeIs(RecordTypes::InputType);
    return ReadValue<Pads>("incomplete mapped input record");
}

s32 BasePlayer::ReadRng()
{
    ValidateNextTypeIs(RecordTypes::Rng);

    return ReadValue<s32>("incomplete random state record");
}

u32 BasePlayer::ReadTicks()
{
    ValidateNextTypeIs(RecordTypes::SysTicks);

    return ReadValue<u32>("incomplete clock record");
}

u32 BasePlayer::ReadSyncPoint()
{
    ValidateNextTypeIs(RecordTypes::SyncPoint);

    return ReadValue<u32>("incomplete synchronization point");
}

RecordTypes BasePlayer::PeekNextType()
{
    if (!mHarnessReplay)
    {
        return static_cast<RecordTypes>(mFile.PeekU32());
    }
    const u32 position = mFile.Pos();
    RecordTypes type{};
    if (!mFile.Read(type))
    {
        ReplayError("unexpected end of recording");
    }
    mFile.Seek(position, AutoFILE::SeekMode::Start);
    return type;
}

RecordedEvent BasePlayer::ReadEvent()
{
    ValidateNextTypeIs(RecordTypes::EventPoint);

    return ReadValue<RecordedEvent>("incomplete input event");
}

std::vector<u8> BasePlayer::ReadBuffer()
{
    ValidateNextTypeIs(RecordTypes::Buffer);

    const u32 len = ReadValue<u32>("missing buffer length");
    std::vector<u8> tmp;
    if (len > 0)
    {
        const auto position = static_cast<s64>(mFile.Pos());
        const auto size = static_cast<s64>(mFile.FileSize());
        if (len > size - position)
        {
            ReplayError("invalid recorded buffer length");
        }
        tmp.resize(len);
        if (!mFile.Read(tmp))
        {
            ReplayError("incomplete recorded buffer");
        }
    }
    return tmp;
}

static const char_type* RecordTypeString(RecordTypes type)
{
    switch (type)
    {
        case RecordTypes::FrameCounter:
            return "FrameCounter";

        case RecordTypes::ObjectCounter:
            return "ObjectCounter";

        case RecordTypes::ObjectStates:
            return "ObjectStates";

        case RecordTypes::AliveObjectStates:
            return "AliveObjectStates";

        case RecordTypes::Rng:
            return "Rng";

        case RecordTypes::SysTicks:
            return "SysTicks";

        case RecordTypes::SyncPoint:
            return "SyncPoint";

        case RecordTypes::InputType:
            return "InputType";

        case RecordTypes::EventPoint:
            return "EventPoint";

        case RecordTypes::Buffer:
            return "Buffer";

        case RecordTypes::ReplayState:
            return "ReplayState";

        case RecordTypes::ReplayEnd:
            return "ReplayEnd";

        default:
            return "Unknown";
    }
}

void BasePlayer::ValidateNextTypeIs(RecordTypes type)
{
    RecordTypes actualType{};
    if (!mFile.Read(actualType))
    {
        ReplayError("unexpected end while reading a record type");
    }
    if (actualType != type)
    {
        LOG_ERROR("Wrong record type. Read %s (%u) from file but expected %s",
                  RecordTypeString(actualType), static_cast<u32>(actualType), RecordTypeString(type));
        ReplayError("record type differs");
    }
}

bool BasePlayer::ValidateReplayState(const RecordedReplayState& state)
{
    ValidateNextTypeIs(RecordTypes::ReplayState);
    const auto expected = ReadValue<RecordedReplayState>("incomplete gameplay state record");
    if (expected.mWorldFrame == state.mWorldFrame && expected.mLevel == state.mLevel
        && expected.mPath == state.mPath && expected.mCamera == state.mCamera
        && expected.mAbeX == state.mAbeX && expected.mAbeY == state.mAbeY
        && expected.mAbeHealth == state.mAbeHealth && expected.mModal == state.mModal)
    {
        return true;
    }
    LOG_ERROR("Expected frame=%u camera=%d/%d/%d abe=%d,%d,%d modal=%d, got frame=%u camera=%d/%d/%d abe=%d,%d,%d modal=%d",
              expected.mWorldFrame, expected.mLevel, expected.mPath, expected.mCamera, expected.mAbeX,
              expected.mAbeY, expected.mAbeHealth, expected.mModal, state.mWorldFrame, state.mLevel, state.mPath,
              state.mCamera, state.mAbeX, state.mAbeY, state.mAbeHealth, state.mModal);
    return false;
}

void BasePlayer::FinishReplay()
{
    ValidateNextTypeIs(RecordTypes::ReplayEnd);
    if (std::fgetc(mFile.GetFile()) != EOF || std::ferror(mFile.GetFile()))
    {
        ReplayError("invalid data after recording terminator");
    }
    mFile.Close();
}

void BaseGameAutoPlayer::ProcessCommandLine(FileSystem& fs, const CommandLineOptions& options)
{
    std::optional<u32> harnessFlags;
    if (options.mOddyseeTestModsEnabled)
    {
        harnessFlags = (*options.mOddyseeTestModsEnabled ? kAllModsFlag : 0u)
            | (options.mOddyseeTestRestore ? kFixtureFlag : 0u);
    }
    mHarnessReplay = harnessFlags && (options.mRecordFile || options.mPlayFile);
    mUsesScriptedKeyboard = options.mOddyseeTestInputFile.has_value();
    if (options.mRecordFile)
    {
        mRecorder.Init(fs, options.mRecordFile->c_str(), options.mFlushRecording, harnessFlags);
        mMode = Mode::Record;
    }
    else if (options.mPlayFile)
    {
        mPlayer.Init(fs, options.mPlayFile->c_str(), harnessFlags);
        mHarnessReplay = mPlayer.IsHarnessReplay();
        mMode = Mode::Play;

        mIgnoreDesyncs = options.mIgnoreDesyncs;
    }
}

void BaseGameAutoPlayer::BeginEventPump()
{
    if (mHarnessReplay && !mDisabled && (IsRecording() || IsPlaying()))
    {
        mPlayer.SetReplayStep(++mReplayStep);
    }
}

bool BaseGameAutoPlayer::TryFinishHarnessReplay(bool stopRecording)
{
    if (mHarnessReplay && !mDisabled
        && ((IsRecording() && stopRecording) || (IsPlaying() && PeekNextType() == RecordTypes::ReplayEnd)))
    {
        FinishHarnessReplay();
        return true;
    }
    return false;
}

void BaseGameAutoPlayer::FinishHarnessReplay()
{
    if (mHarnessReplay && (IsRecording() || IsPlaying()))
    {
        if (IsRecording())
        {
            mRecorder.FinishReplay();
        }
        else
        {
            mPlayer.FinishReplay();
        }
        mMode = Mode::Done;
        LOG_INFO("AO replay complete step=%llu", static_cast<unsigned long long>(mReplayStep));
    }
}

void BaseGameAutoPlayer::InterruptPlayback()
{
    if (mHarnessReplay)
    {
        mPlayer.ReplayError("window closed before playback finished");
    }
}

void BaseGameAutoPlayer::ObserveReplayState(const RecordedReplayState& state)
{
    if (!mHarnessReplay || mDisabled)
    {
        return;
    }
    if (IsRecording())
    {
        mRecorder.SaveReplayState(state);
    }
    else if (IsPlaying() && !mPlayer.ValidateReplayState(state))
    {
        mPlayer.ReplayError("gameplay state differs");
    }
    const auto& previous = mLastReplayState;
    if (previous && state.mWorldFrame < previous->mWorldFrame)
    {
        ++mRestoreEpoch;
    }
    if (!previous || state.mWorldFrame < previous->mWorldFrame || state.mLevel != previous->mLevel
        || state.mPath != previous->mPath || state.mCamera != previous->mCamera
        || state.mModal != previous->mModal || state.mAbeHealth != previous->mAbeHealth)
    {
        LOG_INFO("AO replay state step=%llu epoch=%u frame=%u camera=%d/%d/%d abe=%d,%d,%d modal=%d",
                 static_cast<unsigned long long>(mReplayStep), mRestoreEpoch, state.mWorldFrame, state.mLevel,
                 state.mPath, state.mCamera, state.mAbeX, state.mAbeY, state.mAbeHealth, state.mModal);
    }
    mLastReplayState = state;
}

RecordTypes BaseGameAutoPlayer::PeekNextType()
{
    return mPlayer.PeekNextType();
}

void BaseGameAutoPlayer::RecordEvent(const RecordedEvent& event)
{
    if (!mDisabled && IsRecording())
    {
        mRecorder.SaveEvent(event);
    }
}

RecordedEvent BaseGameAutoPlayer::GetEvent()
{
    RecordedEvent event = {};
    if (!mDisabled && IsPlaying())
    {
        event = mPlayer.ReadEvent();
    }
    return event;
}

u32 BaseGameAutoPlayer::GetInput(u32 padIdx)
{
    if (!mDisabled)
    {
        if (mMode == Mode::Play)
        {
            Pads data = mPlayer.ReadInput();
            return data.mPads[padIdx];
        }
        else
        {
            Pads data = {};
            data.mPads[padIdx] = ReadInput(padIdx);
            if (mMode == Mode::Record)
            {
                mRecorder.SaveInput(data);
            }
            return data.mPads[padIdx];
        }
    }
    return 0;
}

void BaseGameAutoPlayer::ValidateObjectStates()
{
    if (!mDisabled)
    {
        if (mMode == Mode::Play)
        {
            if (!mPlayer.ValidateObjectStates())
            {
                if (!mIgnoreDesyncs)
                {
                    mPlayer.ReplayError("object state differs, see the preceding comparison");
                }
                else
                {
                    static bool warned = false;
                    if (!warned)
                    {
                        LOG_ERROR("!!!! Play back has de-synced, attempting to carry on");
                        warned = true;
                    }
                }
            }
        }
        else if (mMode == Mode::Record)
        {
            mRecorder.SaveObjectStates();
        }
    }
}

s32 BaseGameAutoPlayer::Rng(s32 rng)
{
    if (!mDisabled)
    {
        if (IsRecording())
        {
            mRecorder.SaveRng(rng);
            return rng;
        }
        else if (IsPlaying())
        {
            const s32 readRng = mPlayer.ReadRng();
            if (readRng != rng)
            {
                LOG_ERROR("RNG differs, recording %d, simulation %d", readRng, rng);
                mPlayer.ReplayError("random state differs");
            }
            return readRng;
        }
    }
    return rng;
}

u32 BaseGameAutoPlayer::SysGetTicks()
{
    if (!mDisabled)
    {
        if (IsRecording())
        {
            const u32 ticks = SYS_GetTicks();
            mRecorder.SaveTicks(ticks);
            return ticks;
        }
        else if (IsPlaying())
        {
            const u32 readTicks = mPlayer.ReadTicks();
            return readTicks;
        }
    }
    return SYS_GetTicks();
}

std::vector<u8> BaseGameAutoPlayer::RestoreFileBuffer(const std::vector<u8>& buffer)
{
    if (!mDisabled)
    {
        if (IsRecording())
        {
            mRecorder.SaveBuffer(buffer);
        }
        else if (IsPlaying())
        {
            return mPlayer.ReadBuffer();
        }
    }
    return buffer;
}

void BaseGameAutoPlayer::SyncPoint(u32 syncPointId)
{
    if (!mDisabled)
    {
        if (IsRecording())
        {
            mRecorder.SaveSyncPoint(syncPointId);
        }
        else if (IsPlaying())
        {
            const u32 readSyncPoint = mPlayer.ReadSyncPoint();
            if (readSyncPoint != syncPointId)
            {
                LOG_ERROR("Sync point differs, recording %u, simulation %u", readSyncPoint, syncPointId);
                mPlayer.ReplayError("synchronization point differs");
            }
        }
    }
}

void BaseGameAutoPlayer::DisableRecorder()
{
    if (!mDisabled)
    {
        //LOG_INFO("Auto player state paused");
        mDisabled = true;
    }
}

void BaseGameAutoPlayer::EnableRecorder()
{
    if (mDisabled)
    {
        mDisabled = false;
        //LOG_INFO("Auto player state resumed");
    }
}
