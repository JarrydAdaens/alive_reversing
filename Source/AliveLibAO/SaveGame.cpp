#include "stdafx_ao.h"
#include "Abe.hpp"
#include "../relive_lib/Collisions.hpp"
#include "../relive_lib/Shadow.hpp"
#include "Elum.hpp"
#include "Engine.hpp"
#include "../relive_lib/GameObjects/Grenade.hpp"
#include "Input.hpp"
#include "SaveGame.hpp"
#include "ControllerRecording.hpp"
#include "MusicController.hpp"
#include "Mudokon.hpp"
#include "ResourceManagerWrapper.hpp"
#include "../relive_lib/GameObjects/GasCountDown.hpp"
#include "nlohmann/json.hpp"
#include "../relive_lib/data_conversion/AOSaveConverter.hpp"
#include "../relive_lib/data_conversion/AOSaveSerialization.hpp"
#include "../relive_lib/data_conversion/data_conversion.hpp"
#include <filesystem>
#include <set>
#include "Map.hpp"
#include "GameEnderController.hpp"
#include "../relive_lib/BinaryPath.hpp"

namespace AO {

extern s16 gRescuedMudokons;
extern s16 gKilledMudokons;

static SaveData sSaveToLoadBuffer = {};

struct NamedCheckpoint final
{
    SaveData mSave = {};
    bool mUsesStockPaths = false;
    std::optional<RetailSaveBytes> mImportedRetailBytes;
};

static NamedCheckpoint sNamedCheckpoint;

void Kill_Objects()
{
    for (s32 i = 0; i < 2; i++)
    {
        for (s32 j = 0; j < gBaseGameObjects->Size(); j++)
        {
            BaseGameObject* pObj = gBaseGameObjects->ItemAt(j);
            if (!pObj)
            {
                break;
            }

            // OG BaseGameObject name = Task ?
            //Debug_Print_Stub_48DD70("pTask = 0x%lx\n", pObjIter);

            // Kill during a reset and there are no references
            if (!pObj->GetSurviveDeathReset() && pObj->mChaseCounter == 0)
            {
                // So die
                j = gBaseGameObjects->RemoveAt(j);
                relive_delete pObj;
            }
        }
    }
}

void SaveGame::LoadFromMemory(SaveData* pData, s32 bKillObjects, BaseMap& map)
{
    TRACE_ENTRYEXIT;

    if (bKillObjects)
    {
        Kill_Objects();
    }

    // Legacy SaveData is a flatter, older format than AbeSaveState (no TLV
    // bly flags, no Guid object references, no handstone/portal/well
    // state) - fields it doesn't have are left at AbeSaveState's defaults,
    // same as a freshly spawned Abe. This is what lets LoadFromMemory reach
    // Abe::CreateFromSaveState/QuikSave::RestoreWorldInfo generically
    // instead of poking Map fields directly.
    AbeSaveState abeState = {};
    abeState.mIsAbeControlled = true;
    abeState.mXPos = FP_FromInteger(pData->mAbe_XPos);
    abeState.mYPos = FP_FromInteger(pData->mAbe_YPos);
    abeState.mCurrentPath = pData->mCurrentPath;
    abeState.mCurrentLevel = pData->mCurrentLevel;
    abeState.mSpriteScale = pData->mAbe_SpriteScale;
    abeState.mScale = pData->mAbe_SpriteScale >= FP_FromInteger(1) ? Scale::Fg : Scale::Bg;
    abeState.mRed = 128;
    abeState.mGreen = 128;
    abeState.mBlue = 128;
    abeState.bAnimFlipX = (pData->mAbe_FlipX & 1) != 0;
    abeState.mCurrentMotion = eAbeMotions::Motion_0_Idle;
    abeState.mPreviousMotion = eAbeMotions::Motion_0_Idle;
    abeState.mNextMotion = eAbeMotions::Motion_0_Idle;
    abeState.mKnockdownMotion = eAbeMotions::None_m1;
    abeState.mCurrentFrame = 0;
    abeState.mRenderLayer = static_cast<s8>(abeState.mScale == Scale::Fg
        ? Layer::eLayer_AbeMenu_32
        : Layer::eLayer_AbeMenu_Half_13);
    abeState.mFrameChangeCounter = 1;
    abeState.mAnimRender = true;
    abeState.mShadowEnabled = true;
    abeState.mIsDrawable = true;
    abeState.mHealth = FP_FromInteger(1);
    abeState.mCollisionLineType = pData->mAbe_LineType;
    abeState.mLastLineYPos = static_cast<u16>(pData->mAbe_YPos);
    abeState.mSay = -1;
    abeState.mInternalState = static_cast<s16>(pData->mAbe_StoneState);
    abeState.mGnFrame = 0;
    abeState.mTimer = pData->mAbe_Timer;
    abeState.mRegenHealthTimer = static_cast<s32>(sGnFrame);

    abeState.mContinuePointTopLeft = pData->mAbe_ContinuePointTopLeft;
    abeState.mContinuePointBottomRight = pData->mAbe_ContinuePointBottomRight;
    abeState.mContinuePointCamera = pData->mAbe_ContinuePoint_Camera;
    abeState.mContinuePointPath = pData->mAbe_ContinuePointPath;
    abeState.mContinuePointLevel = pData->mAbe_ContinuePointLevel;
    abeState.mContinuePointZoneNumber = pData->mAbe_ContinuePointZoneNumber;
    abeState.mContinuePointClearFromId = pData->mAbe_ContinuePointClearFromId;
    abeState.mContinuePointClearToId = pData->mAbe_ContinuePointClearToId;
    abeState.mContinuePointSpriteScale = pData->mAbe_ContinuePointSpriteScale;
    abeState.mAbeRespawnFlipX = abeState.bAnimFlipX;
    abeState.mSavedRingTimer = pData->mAbe_SavedRingTimer;
    abeState.mSavedHaveShrykull = pData->mAbe_SavedHaveShrykull;

    abeState.mRingPulseTimer = pData->mAbe_RingPulseTimer;
    abeState.mHaveShrykull = pData->mAbe_HaveShrykull;

    abeState.mThrowableCount = static_cast<s8>(pData->mAbe_ThrowableCount);
    abeState.mParamoniaDone = (pData->mAbe_ParamoniaDone & 1) != 0;
    abeState.mScrabaniaDone = (pData->mAbe_ScrabaniaDone & 1) != 0;
    abeState.mLandSoft = true;

    Abe::CreateFromSaveState(abeState, map.GetResourceManager(), map);

    gRescuedMudokons = pData->mRescuedMudokons;
    gKilledMudokons = pData->mKilledMudokons;

    GameEnderController::gRestartRuptureFarmsSavedMuds = pData->field_2A4_restartRuptureFarmsSavedMudokons;
    GameEnderController::gRestartRuptureFarmsKilledMuds = pData->mRestartRuptureFarmsKilledMuds;

    gAbe->mbGotShot = 0;
    gAbe->mShrivel = false;

    if (pData->mDeathGasTimer)
    {
        gDeathGasTimer = static_cast<s32>(sGnFrame) - pData->mDeathGasTimer;
    }
    else
    {
        gDeathGasTimer = 0;
    }

    MusicController::static_PlayMusic(MusicController::MusicTypes::eType0, gAbe, 0, 0);

    map.SetActiveCam(
        pData->mCurrentLevel,
        pData->mCurrentPath,
        pData->mCurrentCamera,
        CameraSwapEffects::eInstantChange_0,
        {},
        1);
}

const s8 word_4BC670[6][8] = {
    {0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x00, 0x00},
    {0x01, 0x02, 0x03, 0x0A, 0x00, 0x00, 0x00, 0x00},
    {0x05, 0x07, 0x09, 0x0C, 0x0D, 0x00, 0x00, 0x00},
    {0x04, 0x08, 0x0B, 0x0E, 0x00, 0x00, 0x00, 0x00},
    {0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56}};

const char_type* rawLevelNames[] = {
    nullptr,
    "RuptureFarms     ",
    "Stockyard Escape ",
    "Paramonia        ",
    "Paramonian Temple",
    "Stockyard Escape ",
    "Stockyard Return ",
    nullptr,
    "Scrabania        ",
    "Scrabanian Temple",
    nullptr,
    nullptr,
    "The Boardroom    ",
    "Rupture Farms II ",
    "Paramonian Chase ",
    "Scrabania Chase  ",
};

s16 SaveGame::GetPathId(s16 pathToFind, s16* outFoundPathRow)
{
    s16 path_id = -1;
    for (s16 i = 0; i < 4; i++)
    {
        for (s32 j = 0; j < 8; j++)
        {
            const auto path = word_4BC670[i][j];
            if (!path)
            {
                break;
            }
            if (pathToFind == path)
            {
                if (outFoundPathRow)
                {
                    *outFoundPathRow = i;
                }
                return path_id;
            }
        }
    }
    return path_id;
}

void SaveGame::SaveToMemory(SaveData* pSaveData, BaseMap& map)
{
    pSaveData->mCurrentLevel = map.mCurrentLevel;
    pSaveData->mAbe_ContinuePointClearFromId = gAbe->mContinuePointClearFromId;
    pSaveData->mAbe_ContinuePointTopLeft = gAbe->mContinuePointTopLeft;
    pSaveData->mAbe_ContinuePointBottomRight = gAbe->mContinuePointBottomRight;
    pSaveData->mAbe_ContinuePointZoneNumber = gAbe->mContinuePointZoneNumber;
    pSaveData->mAbe_ContinuePointLevel = gAbe->mContinuePointLevel;
    pSaveData->mAbe_ContinuePointClearToId = gAbe->mContinuePointClearToId;
    pSaveData->mAbe_ContinuePoint_Camera = gAbe->mContinuePointCamera;
    pSaveData->mAbe_SavedRingTimer = gAbe->field_150_saved_ring_timer;
    pSaveData->mAbe_ContinuePointPath = gAbe->mContinuePointPath;
    pSaveData->mAbe_RingPulseTimer = gAbe->mRingPulseTimer;
    pSaveData->mAbe_ContinuePointSpriteScale = gAbe->mContinuePointSpriteScale;
    pSaveData->mRescuedMudokons = gRescuedMudokons;
    pSaveData->mAbe_SavedHaveShrykull = gAbe->field_154_bSavedHaveShrykull;
    pSaveData->field_2A4_restartRuptureFarmsSavedMudokons = GameEnderController::gRestartRuptureFarmsSavedMuds;
    pSaveData->mAbe_HaveShrykull = gAbe->mHaveShrykull;
    pSaveData->mCurrentPath = map.mCurrentPath;
    pSaveData->mKilledMudokons = gKilledMudokons;
    pSaveData->mCurrentCamera = map.mCurrentCamera;
    pSaveData->mRestartRuptureFarmsKilledMuds = GameEnderController::gRestartRuptureFarmsKilledMuds;
    const bool isSlapping = gAbe->mCurrentMotion == eAbeMotions::Motion_165_SlapMudokon;
    pSaveData->mAbe_CurrentFrame = isSlapping ? 0 : static_cast<u16>(gAbe->GetAnimation().GetCurrentFrame());
    pSaveData->mAbe_CurrentMotion = isSlapping ? eAbeMotions::Motion_0_Idle : gAbe->mCurrentMotion;
    pSaveData->mAbe_XPos = FP_GetExponent(gAbe->mXPos);
    pSaveData->mAbe_YPos = FP_GetExponent(gAbe->mYPos);

    if (gAbe->BaseAliveGameObjectCollisionLine)
    {
        pSaveData->mAbe_LineType = gAbe->BaseAliveGameObjectCollisionLine->mLineType;
    }
    else
    {
        pSaveData->mAbe_LineType = eLineTypes::eFloor_0;
    }

    pSaveData->mAbe_Health = gAbe->mHealth;
    pSaveData->mAbe_FlipX = gAbe->GetAnimation().GetFlipX();
    pSaveData->mAbe_SpriteScale = gAbe->GetSpriteScale();
    pSaveData->mAbe_StoneState = static_cast<s32>(gAbe->field_110_state.raw);
    pSaveData->mAbe_GnFrame = gAbe->field_114_gnFrame;
    pSaveData->mAbe_Timer = gAbe->field_118_timer;
    pSaveData->mAbe_ThrowableCount = gAbe->field_19C_throwable_count;
    pSaveData->mAbe_ScrabaniaDone = gAbe->mScrabaniaDone;
    pSaveData->mInfiniteGrenades = gInfiniteThrowables ? -1 : 0;
    pSaveData->mAbe_ParamoniaDone = gAbe->mParamoniaDone;
    pSaveData->mElumExists = gElum != nullptr;

    if (gElum)
    {
        pSaveData->mControllingElum = sControlledCharacter == gElum;
        pSaveData->mElum_RespawnOnDead = gElum->mRespawnOnDead;
        pSaveData->mElum_ContinuePointRect = gElum->mContinuePointRect;
        pSaveData->mElum_PreviousContinueZonePointNumber = gElum->mPreviousContinuePointZoneNumber;
        pSaveData->mElum_AbeZoneNumber = gElum->mAbeZoneNumber;
        pSaveData->mElum_ContinuePointPath = gElum->mContinuePointPath;
        pSaveData->mElum_ContinuePointLevel = gElum->mContinuePointLevel;
        pSaveData->mElum_ContinuePointSpriteScale = gElum->mContinuePointSpriteScale;
        pSaveData->mElum_CurrentLevel = gElum->mCurrentLevel;
        pSaveData->mElum_CurrentPath = gElum->mCurrentPath;
        pSaveData->mElum_XPos = FP_GetExponent(gElum->mXPos);
        pSaveData->mElum_YPos = FP_GetExponent(gElum->mYPos);

        if (gElum->BaseAliveGameObjectCollisionLine)
        {
            pSaveData->mElum_LineType = gElum->BaseAliveGameObjectCollisionLine->mLineType;
        }
        else
        {
            pSaveData->mElum_LineType = eLineTypes::eNone_m1;
        }

        pSaveData->mElum_CurrentMotion = gElum->mCurrentMotion;
        pSaveData->mElum_FlipX = gElum->GetAnimation().GetFlipX();
        pSaveData->mElum_BrainIdx = gElum->mBrainIdx;
        pSaveData->mElum_DontFollowAbe = gElum->mDontFollowAbe;
        pSaveData->mElum_HoneyXPos = gElum->mHoneyXPos;
        pSaveData->mElum_BrainSubState = gElum->mBrainSubState;
        pSaveData->mElum_HoneyCamera = gElum->mHoneyCamera;
        pSaveData->mElum_StrugglingWithBees = gElum->mStrugglingWithBees;
        pSaveData->mElum_StungByBees = gElum->mStungByBees;
        pSaveData->mElum_Falling = gElum->mFalling;
        pSaveData->mElum_FoundHoney = gElum->mFoundHoney;
    }

    if (gDeathGasTimer)
    {
        pSaveData->mDeathGasTimer = (sGnFrame - gDeathGasTimer <= 1) ? 1 : sGnFrame - gDeathGasTimer;
    }
    else
    {
        pSaveData->mDeathGasTimer = 0;
    }
    pSaveData->mCurrentControllerIdx = Input().CurrentController() == InputObject::PadIndex::First ? 0 : 1;

    // Converted saves and demos can carry the original binary BLY payload.
    // Named checkpoints use GUIDs to keep their progress tied to map objects.
}


namespace {

bool HasStockPathSources(BaseMap& map)
{
    const auto& paths = map.GetLoadedPaths();
    const auto levelDirectory = std::filesystem::path("relive_data") / "ao" / "levels"
        / ToString(MapWrapper::ToAO(map.mCurrentLevel));
    return !paths.empty() && std::all_of(paths.begin(), paths.end(), [&](const auto& path) {
        const auto stockPath = levelDirectory / std::to_string(path->GetPathId()) / "path.json";
        return std::filesystem::path(path->JsonFileName()).lexically_normal() == stockPath;
    });
}

} // namespace

void SaveGame::CaptureCheckpoint(BaseMap& map)
{
    sNamedCheckpoint = {};
    sNamedCheckpoint.mUsesStockPaths = HasStockPathSources(map);
    auto& save = sNamedCheckpoint.mSave;
    SaveToMemory(&save, map);
    save.mModTimeline = static_cast<const Map&>(map).CaptureModTimeline();
    auto& world = save.mNamedSaveWorld.emplace();
    world.mSwitchStates = gSwitchStates;
    for (const auto& path : map.GetLoadedPaths())
    {
        for (const auto& camera : path->GetCameras())
        {
            for (const auto& tlv : camera->mTlvs.mTlvs)
            {
                // Match the original named format. Live objects are spawned from
                // their TLVs, while previously destroyed objects stay gone.
                const bool destroyed = tlv->mTlvFlags.Get(relive::eBit2_Destroyed)
                    && !tlv->mTlvFlags.Get(relive::eBit1_Created);
                world.mTlvs.emplace(tlv->mId, NamedSaveWorld::TlvState{destroyed, tlv->mTlvSpecificMeaning});
            }
        }
    }

    // Named saves recreate living actors from TLVs. At capture time a permanent
    // removal can already be committed while its original TLV still reads Created.
    // Use the live actor's removal decision, irrespective of the optional ledger.
    for (s32 index = 0; index < gBaseGameObjects->Size(); ++index)
    {
        const auto* object = gBaseGameObjects->ItemAt(index);
        if (!object || (object->Type() != ReliveTypes::eMudokon && object->Type() != ReliveTypes::eRingOrLiftMud))
        {
            continue;
        }

        const auto& worker = static_cast<const Mudokon&>(*object);
        if (worker.ShouldDestroyTlvOnRemoval())
        {
            if (const auto tlv = world.mTlvs.find(worker.TlvId()); tlv != world.mTlvs.end())
            {
                tlv->second.mDestroyed = true;
            }
        }
        if (worker.HasFatalInjury())
        {
            // The original campaign counter advances at teardown. This save skips
            // that teardown on load because it has already omitted the worker.
            ++save.mKilledMudokons;
        }
    }
}

std::shared_ptr<const NamedCheckpoint> SaveGame::CaptureNamedCheckpoint()
{
    return std::make_shared<const NamedCheckpoint>(sNamedCheckpoint);
}

void SaveGame::RestoreNamedCheckpoint(const NamedCheckpoint& checkpoint)
{
    sNamedCheckpoint = checkpoint;
}

void SaveGame::RestoreNamedWorld(const SaveData& save, BaseMap& map)
{
    if (!save.mNamedSaveWorld)
    {
        // Older JSON saved the retail switch table at the start of its buffer.
        std::memcpy(gSwitchStates.mData, save.field_2B0_pSaveBuffer, sizeof(gSwitchStates.mData));
        return;
    }

    const auto& world = *save.mNamedSaveWorld;
    gSwitchStates = world.mSwitchStates;
    bool matchesLoadedWorld = map.mCurrentLevel == save.mCurrentLevel && map.mCurrentPath == save.mCurrentPath
        && map.mCurrentCamera == save.mCurrentCamera && HasStockPathSources(map);
    std::set<Guid> restoredIds;
    for (const auto& path : map.GetLoadedPaths())
    {
        for (const auto& camera : path->GetCameras())
        {
            for (const auto& tlv : camera->mTlvs.mTlvs)
            {
                const auto state = world.mTlvs.find(tlv->mId);
                if (matchesLoadedWorld)
                {
                    matchesLoadedWorld = state != world.mTlvs.end() && restoredIds.insert(tlv->mId).second;
                }
                if (state != world.mTlvs.end())
                {
                    tlv->mTlvFlags.Clear(relive::eBit1_Created);
                    tlv->mTlvFlags.Set(relive::eBit2_Destroyed, state->second.mDestroyed);
                    tlv->mTlvSpecificMeaning = state->second.mMeaning;
                }
            }
        }
    }
    // A native Save As can now export the original named snapshot. The
    // encoder independently validates its ordered stock layout before writing.
    sNamedCheckpoint.mUsesStockPaths = matchesLoadedWorld && restoredIds.size() == world.mTlvs.size();
}

namespace {

Guid FindLegacyCheckpoint(const SaveData& save, Map& map)
{
    if (save.mAbe_ContinuePointLevel != map.mCurrentLevel || save.mAbe_ContinuePointPath != map.mCurrentPath
        || save.mAbe_ContinuePoint_Camera != map.mCurrentCamera)
    {
        return {};
    }

    const auto cameraName = std::to_string(save.mAbe_ContinuePoint_Camera);
    Guid checkpoint;
    for (const auto& path : map.GetLoadedPaths())
    {
        if (path->GetPathId() != static_cast<u32>(save.mAbe_ContinuePointPath))
        {
            continue;
        }
        for (const auto& camera : path->GetCameras())
        {
            if (camera->mName != cameraName)
            {
                continue;
            }
            for (const auto& tlv : camera->mTlvs.mTlvs)
            {
                if (tlv->mTlvType != ReliveTypes::eContinuePoint)
                {
                    continue;
                }
                const auto& point = static_cast<const relive::Path_ContinuePoint&>(*tlv);
                if (point.mZoneNumber == save.mAbe_ContinuePointZoneNumber
                    && point.mTopLeftX == save.mAbe_ContinuePointTopLeft.x && point.mTopLeftY == save.mAbe_ContinuePointTopLeft.y
                    && point.mBottomRightX == save.mAbe_ContinuePointBottomRight.x && point.mBottomRightY == save.mAbe_ContinuePointBottomRight.y
                    && point.mClearFromId == save.mAbe_ContinuePointClearFromId && point.mClearToId == save.mAbe_ContinuePointClearToId)
                {
                    if (!point.mId.IsValid() || checkpoint.IsValid())
                    {
                        return {};
                    }
                    checkpoint = point.mId;
                }
            }
        }
    }
    return checkpoint;
}

RescueProgressSnapshot LegacyRescueProgress(const SaveData& save, const Map& map)
{
    RescueProgressSnapshot progress;
    auto& incomplete = progress.mIncompleteAreas;
    using Area = RescueArea;
    using Level = EReliveLevelIds;
    const auto area = RescueProgress::AreaFor(map.mCurrentLevel, map.mCurrentPath);
    if (area != Area::eUnknown && area != Area::eNoRescues)
    {
        incomplete.insert(area);
    }

    // Campaign counters don't identify individual workers. Mark earlier reachable
    // chapters unknown as well, while keeping genuinely new chapters trackable.
    if (map.mCurrentLevel != Level::eRuptureFarms)
    {
        incomplete.insert(Area::eRuptureFarms);
    }
    if (map.mCurrentLevel != Level::eRuptureFarms && map.mCurrentLevel != Level::eStockYards)
    {
        incomplete.insert(Area::eStockyardEscape);
    }

    const auto level = map.mCurrentLevel;
    const bool bothTemplesVisited = level == Level::eStockYardsReturn || level == Level::eRuptureFarmsReturn
        || level == Level::eBoardRoom;
    // The flags are set at the Monsaic well, before reaching either temple.
    if (bothTemplesVisited || (save.mAbe_ParamoniaDone && level != Level::eForest) || level == Level::eForestChase)
    {
        incomplete.insert(Area::eParamonianTemple);
    }
    if (bothTemplesVisited || (save.mAbe_ScrabaniaDone && level != Level::eDesert) || level == Level::eDesertEscape)
    {
        incomplete.insert(Area::eScrabanianTemple);
    }

    if (area >= Area::eZulag1 && area <= Area::eBoardRoom)
    {
        for (const auto zulag : {Area::eZulag1, Area::eZulag2, Area::eZulag3, Area::eZulag4})
        {
            if (zulag <= area)
            {
                incomplete.insert(zulag);
            }
        }
    }
    return progress;
}

} // namespace

void SaveGame::RestoreNamedTimeline(const SaveData& save, Map& map)
{
    ModTimeline timeline;
    if (save.mModTimeline)
    {
        timeline = *save.mModTimeline;
    }
    else
    {
        timeline.mRescueProgress = LegacyRescueProgress(save, map);
        timeline.mSacredStones.mActive = FindLegacyCheckpoint(save, map);
    }

    if (sNamedCheckpoint.mUsesStockPaths && save.mNamedSaveWorld)
    {
        auto& progress = timeline.mRescueProgress;
        // Also repair saves already migrated by a build that treated approach levels as visited temples.
        if (map.mCurrentLevel == EReliveLevelIds::eForest)
        {
            progress.mIncompleteAreas.erase(RescueArea::eParamonianTemple);
        }
        else if (map.mCurrentLevel == EReliveLevelIds::eDesert)
        {
            progress.mIncompleteAreas.erase(RescueArea::eScrabanianTemple);
        }
        map.GetRescueProgress().RecoverLegacyArea(progress, map.mCurrentLevel, map.mCurrentPath, *save.mNamedSaveWorld,
                                                static_cast<s16>(save.mRescuedMudokons), static_cast<s16>(save.mKilledMudokons));
    }
    map.RestoreModTimeline(timeline);
    sNamedCheckpoint.mSave.mModTimeline = std::move(timeline);
}

void SaveGame::RestoreNamedElum(const SaveData& save, BaseMap& map)
{
    if (!save.mElumExists)
    {
        return;
    }

    // A camera may already have constructed Elum from an authored TLV.
    if (!gElum)
    {
        Elum::Spawn({}, map.GetResourceManager(), map);
    }
    auto& elum = *gElum;
    elum.RestoreNamedCheckpoint(save);
    if ((save.mControllingElum & 1) == 0 || elum.mCurrentLevel != map.mCurrentLevel || elum.mCurrentPath != map.mCurrentPath)
    {
        return;
    }

    auto& abe = *gAbe;
    abe.mRidingElum = true;
    abe.mXPos = elum.mXPos;
    abe.mYPos = elum.mYPos;
    abe.BaseAliveGameObjectLastLineYPos = elum.BaseAliveGameObjectLastLineYPos;
    abe.BaseAliveGameObjectCollisionLineType = -1;
    abe.SyncToElum(static_cast<s16>(elum.mCurrentMotion));
    abe.mPreviousMotion = abe.mCurrentMotion;
    abe.GetShadow()->mEnabled = false;
    sControlledCharacter = &elum;
    MusicController::static_PlayMusic(MusicController::MusicTypes::eAbeOnElum_1, nullptr, 0, 0);
}

namespace {

bool IsNamedSaveStem(const std::string& stem)
{
    return !stem.empty() && stem.size() < 32 && stem != "." && stem != ".."
        && stem.find_first_of("\\/:") == std::string::npos;
}

bool IsNamedSaveDestinationAvailable(const SaveData& save, BaseMap& map)
{
    // Gameplay levels in Oddysee occupy this range in the engine's level IDs.
    if (save.mCurrentLevel < EReliveLevelIds::eRuptureFarms || save.mCurrentLevel > EReliveLevelIds::eDesertEscape
        || save.mCurrentPath == 0 || save.mCurrentPath >= AO::Path_Get_Num_Paths(save.mCurrentLevel)
        || save.mCurrentCamera < 0 || save.mCurrentCamera > 99
        || !AO::Path_Get_Bly_Record(save.mCurrentLevel, save.mCurrentPath)->mPathData)
    {
        return false;
    }

    try
    {
        return map.GetResourceManager().HasCameraInPath(save.mCurrentLevel, save.mCurrentPath, save.mCurrentCamera);
    }
    catch (const nlohmann::json::exception&)
    {
        return false;
    }
}

bool WriteNamedFile(const std::string& filename, const void* bytes, size_t size,
                    const std::optional<std::filesystem::file_time_type>& timestamp = std::nullopt)
{
    const auto temp = filename + '.' + Guid::NewGuid().ToString() + ".tmp";
    auto* stream = std::fopen(temp.c_str(), "wb");
    if (!stream)
    {
        return false;
    }
    const bool written = std::fwrite(bytes, 1, size, stream) == size;
    const bool closed = std::fclose(stream) == 0;
    std::error_code error;
    if (written && closed)
    {
        if (timestamp)
        {
            std::filesystem::last_write_time(temp, *timestamp, error);
        }
        if (!error)
        {
            std::filesystem::rename(temp, filename, error);
            if (!error)
            {
                return true;
            }
        }
    }
    std::filesystem::remove(temp, error);
    return false;
}

} // namespace

s16 SaveGame::LoadFromFile(const char_type* name, BaseMap& map)
{
    const std::string stem(name);
    if (!IsNamedSaveStem(stem))
    {
        return 0;
    }
    const auto jsonPath = stem + ".json";
    const auto retailPath = stem + ".sav";
    std::error_code jsonError;
    std::error_code retailError;
    const auto jsonTime = std::filesystem::last_write_time(jsonPath, jsonError);
    const auto retailTime = std::filesystem::last_write_time(retailPath, retailError);

    FileSystem fs;
    std::optional<RetailSaveBytes> retailBytes;
    std::optional<SaveData> save;
    const auto tryRetail = [&] {
        RetailSaveBytes bytes{};
        auto file = fs.OpenFile(retailPath.c_str(), "rb");
        if (file.GetFile() && file.FileSize() == static_cast<long>(bytes.size())
            && file.Read(bytes.data(), static_cast<u32>(bytes.size())))
        {
            auto decoded = DecodeRetailSave(bytes);
            if (decoded && IsNamedSaveDestinationAvailable(*decoded, map))
            {
                save = std::move(decoded);
                retailBytes = bytes;
            }
        }
    };
    const bool retailFirst = !retailError && (jsonError || retailTime > jsonTime);
    if (retailFirst)
    {
        tryRetail();
    }
    if (!save && !jsonError)
    {
        try
        {
            const auto data = fs.LoadToString(jsonPath.c_str());
            const auto json = nlohmann::json::parse(data);
            const auto& path = json.at("current_path");
            const auto& camera = json.at("current_camera");
            if (path.is_number_integer() && path.get<s64>() > 0 && path.get<s64>() <= UINT16_MAX
                && camera.is_number_integer() && camera.get<s64>() >= 0 && camera.get<s64>() <= 99)
            {
                auto decoded = json.get<SaveData>();
                if (IsNamedSaveDestinationAvailable(decoded, map))
                {
                    save = std::move(decoded);
                }
            }
        }
        catch (const nlohmann::json::exception&)
        {
            LOG_WARNING("Could not read Oddysee native save '%s'", stem.c_str());
        }
    }
    if (!save && !retailFirst && !retailError)
    {
        tryRetail();
    }
    if (!save)
    {
        return 0;
    }

    if (auto* controller = map.GetResourceManager().ControllerRecording(); controller && controller->WantsNamedSaveIdentity())
    {
        controller->PrepareStart(ControllerRecording::Start::NamedSave, nlohmann::json(*save).dump());
        if (controller->ReplayDone())
        {
            return 0;
        }
    }

    sNamedCheckpoint.mUsesStockPaths = false;
    sNamedCheckpoint.mImportedRetailBytes = std::move(retailBytes);
    sSaveToLoadBuffer = std::move(*save);
    sNamedCheckpoint.mSave = sSaveToLoadBuffer;

    static_cast<Map&>(map).SetPendingNamedSave(sSaveToLoadBuffer);
    LoadFromMemory(&sSaveToLoadBuffer, 1, map);
    gSkipGameObjectUpdates = true;
    Input().SetCurrentController(InputObject::PadIndex::First);
    return 1;
}

std::vector<NamedSave> SaveGame::ListNamedSaves(FileSystem& files)
{
    std::vector<NamedSave> saves;
    const auto addSave = [&](std::string_view file, u32 lastWriteTime)
    {
        const auto isDemoFile = [file](std::string_view prefix, size_t digitCount, std::string_view suffix)
        {
            if (file.size() != prefix.size() + digitCount + suffix.size()
                || file.substr(0, prefix.size()) != prefix
                || file.substr(prefix.size() + digitCount) != suffix)
            {
                return false;
            }
            const auto digits = file.substr(prefix.size(), digitCount);
            return std::all_of(digits.begin(), digits.end(), [](char digit) { return digit >= '0' && digit <= '9'; });
        };

        // Older converted data left demo files beside named saves.
        if (isDemoFile("ATTR", 4, ".SAV.json") || isDemoFile("PLAYBK", 2, ".JOY.json"))
        {
            return;
        }

        std::string name(file.substr(0, file.rfind('.')));
        if (!IsNamedSaveStem(name))
        {
            return;
        }
        const auto existing = std::find_if(saves.begin(), saves.end(), [&](const NamedSave& save)
        {
            return save.mName == name;
        });
        if (existing != saves.end())
        {
            existing->mLastWriteTime = std::max(existing->mLastWriteTime, lastWriteTime);
        }
        else
        {
            saves.push_back({std::move(name), lastWriteTime});
        }
    };

    files.EnumerateDirectory("*.json", addSave);
    files.EnumerateDirectory("*.sav", addSave);
    std::sort(saves.begin(), saves.end(), [](const NamedSave& left, const NamedSave& right)
    {
        return _strcmpi(left.mName.c_str(), right.mName.c_str()) < 0;
    });
    return saves;
}

bool SaveGame::SaveToFile(const char_type* name)
{
    const std::string stem(name);
    if (!IsNamedSaveStem(stem))
    {
        return false;
    }

    const nlohmann::json json = sNamedCheckpoint.mSave;
    const auto jsonText = json.dump(4);
    const auto jsonPath = stem + ".json";
    if (!WriteNamedFile(jsonPath, jsonText.data(), jsonText.size()))
    {
        return false;
    }

    const auto retailBytes = sNamedCheckpoint.mImportedRetailBytes ? sNamedCheckpoint.mImportedRetailBytes
        : sNamedCheckpoint.mUsesStockPaths ? EncodeRetailSave(sNamedCheckpoint.mSave) : std::nullopt;
    if (retailBytes)
    {
        // Equal timestamps prefer the native file and its complete timeline.
        // An external retail save written later is still recognized on load.
        std::error_code error;
        const auto timestamp = std::filesystem::last_write_time(jsonPath, error);
        if (error || !WriteNamedFile(stem + ".sav", retailBytes->data(), retailBytes->size(), timestamp))
        {
            LOG_WARNING("Could not export retail Oddysee save '%s'", stem.c_str());
        }
    }
    return true;
}

} // namespace AO
