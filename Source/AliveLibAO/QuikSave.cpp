#include "stdafx_ao.h"
#include "QuikSave.hpp"
#include "ControllerRecording.hpp"
#include "GameEnderController.hpp"
#include "PullRingRope.hpp"
#include "Map.hpp"
#include "Abe.hpp"
#include "SaveGame.hpp"
#include "Slig.hpp"
#include "SligSpawner.hpp"
#include "Scrab.hpp"
#include "Paramite.hpp"
#include "Slog.hpp"
#include "Mudokon.hpp"
#include "SlingMudokon.hpp"
#include "Elum.hpp"
#include "UXB.hpp"
#include "LCDScreen.hpp"
#include "DoorLight.hpp"
#include "MeatSaw.hpp"
#include "Bat.hpp"
#include "BeeNest.hpp"
#include "BeeSwarm.hpp"
#include "../relive_lib/GameObjects/RollingBallStopper.hpp"
#include "../relive_lib/GameObjects/RollingBallShaker.hpp"
#include "../relive_lib/GameObjects/ElectricWall.hpp"
#include "../relive_lib/GameObjects/PossessionFlicker.hpp"
#include "../relive_lib/GameObjects/Dove.hpp"
#include "../relive_lib/GameObjects/SnoozeParticle.hpp"
#include "BeeSwarmHole.hpp"
#include "BellHammer.hpp"
#include "ZBall.hpp"
#include "HoistRocksEffect.hpp"
#include "LiftPoint.hpp"
#include "LiftMover.hpp"
#include "BirdPortal.hpp"
#include "RollingBall.hpp"
#include "MovingBomb.hpp"
#include "FallingItem.hpp"
#include "MeatSack.hpp"
#include "RockSack.hpp"
#include "Rock.hpp"
#include "Meat.hpp"
#include "Honey.hpp"
#include "InvisibleSwitch.hpp"
#include "SecurityClaw.hpp"
#include "SecurityOrb.hpp"
#include "ChimeLock.hpp"
#include "BackgroundGlukkon.hpp"
#include "Lever.hpp"
#include "../relive_lib/GameObjects/Alarm.hpp"
#include "../relive_lib/GameObjects/ParticleBurst.hpp"
#include "../relive_lib/GameObjects/ScreenShake.hpp"
#include "Shrykull.hpp"
#include "DDCheat.hpp"
#include "../relive_lib/BaseMap.hpp"
#include "../relive_lib/GameObjects/GasCountDown.hpp"
#include "../relive_lib/Engine.hpp"
#include "../relive_lib/Events.hpp"
#include "../relive_lib/SwitchStates.hpp"
#include "../relive_lib/SaveStateBase.hpp"
#include "../relive_lib/GameObjects/Grenade.hpp"
#include "../relive_lib/GameObjects/TrapDoor.hpp"
#include "../relive_lib/GameObjects/TimerTrigger.hpp"
#include "../relive_lib/GameObjects/TimedMine.hpp"
#include "../relive_lib/GameObjects/AbilityRing.hpp"
#include "../relive_lib/GameObjects/ThrowableArray.hpp"

extern u8 sRandomSeed;

namespace AO {

extern u8 sSlogRndSeed_9F11C4;

static QuikSaveRandomState CaptureRandomState()
{
    return {sRandomSeed, sSlogRndSeed_9F11C4, gBeesNearAbe};
}

void QuikSave::RestoreRandomState(const QuikSaveRandomState& state)
{
    sRandomSeed = state.mGeneral;
    sSlogRndSeed_9F11C4 = state.mSlog;
    gBeesNearAbe = state.mBeesNearAbe;
}

Quicksave QuikSave::gActiveQuicksaveData;

bool QuikSave::CanUseQuikSave(const BaseMap& map)
{
    const bool canSave = map.GetResourceManager().AllowsOddyseeManualQuikSave()
        && !gAttract && gNumCamSwappers == 0
        && map.mCamState == BaseMap::CamChangeStates::eInactive_0
        && gAbe && sControlledCharacter && gAbe->CanUseQuikSave();

    if (!canSave || !map.GetResourceManager().GetOddyseeModPreferences().mMudokonSlap)
    {
        return canSave;
    }

    for (s32 index = 0; index < gBaseAliveGameObjects->Size(); ++index)
    {
        const auto* actor = gBaseAliveGameObjects->ItemAt(index);
        if (actor && !actor->GetDead()
            && ((actor->Type() == ReliveTypes::eMudokon && static_cast<const Mudokon&>(*actor).IsReactingToSlap())
                || (actor->Type() == ReliveTypes::eSlig && static_cast<const Slig&>(*actor).IsReactingToSlap())))
        {
            return false;
        }
    }
    return true;
}

bool QuikSave::ShouldLoadManualSaveOnDeath()
{
    return gActiveQuicksaveData.mManualSaveIsDeathTarget;
}

bool QuikSave::HasManualSave()
{
    return gActiveQuicksaveData.mWorldInfo.mLevel != EReliveLevelIds::eNone;
}

bool QuikSave::HasCheckpoint()
{
    return gActiveQuicksaveData.mCheckpoint != nullptr;
}

void QuikSave::ClearSession()
{
    gActiveQuicksaveData = {};
}

void QuikSave::ClearManualSave()
{
    gActiveQuicksaveData.mWorldInfo = {};
    gActiveQuicksaveData.mManualSaveIsDeathTarget = false;
    gActiveQuicksaveData.mModTimeline = {};
    gActiveQuicksaveData.mCheckpointAtManualSave.reset();
    gActiveQuicksaveData.mNamedCheckpointAtManualSave.reset();
    gActiveQuicksaveData.mObjectsStateData.WriteRewind();
    gActiveQuicksaveData.mObjectBlyData.WriteRewind();
}

void QuikSave::SaveWorldInfo(QuicksaveWorldInfoBase& pInfo, BaseMap& map)
{
    const PSX_RECT rect = sControlledCharacter->VGetBoundingRect();

    pInfo.mGnFrame = static_cast<s32>(sGnFrame);
    pInfo.mLevel = map.mCurrentLevel;
    pInfo.mPath = map.mCurrentPath;
    pInfo.mCam = map.mCurrentCamera;
    pInfo.mRescuedMudokons = gRescuedMudokons;
    pInfo.mKilledMudokons = gKilledMudokons;
    pInfo.mGasTimer = gDeathGasTimer;
    pInfo.mAbeInvincible = gAbeInvulnerableCheat != 0;
    pInfo.mControlledCharX = static_cast<s16>(FP_GetExponent(sControlledCharacter->mXPos));
    pInfo.mControlledCharY = rect.h;
    pInfo.mControlledCharAtFullScale = sControlledCharacter->GetSpriteScale() == FP_FromInteger(1);
}

void QuikSave::RestoreWorldInfo(const QuicksaveWorldInfoBase& pInfo)
{
    sGnFrame = static_cast<u32>(pInfo.mGnFrame);
    gRescuedMudokons = pInfo.mRescuedMudokons;
    gKilledMudokons = pInfo.mKilledMudokons;
    gDeathGasTimer = pInfo.mGasTimer;
    gAbeInvulnerableCheat = pInfo.mAbeInvincible ? 1 : 0;
}

void QuikSave::DoQuicksave(BaseMap& map)
{
    if (!CanUseQuikSave(map))
    {
        return;
    }

    map.GetResourceManager().RequestLoadingWait(LoadingIcon::eNow);
    SaveWorldInfo(gActiveQuicksaveData.mWorldInfo, map);
    gActiveQuicksaveData.mRandomState = CaptureRandomState();
    gActiveQuicksaveData.mSwitchStates = gSwitchStates;

    gActiveQuicksaveData.mObjectsStateData.WriteRewind();
    for (s32 idx = 0; idx < gBaseGameObjects->Size(); idx++)
    {
        BaseGameObject* pObj = gBaseGameObjects->ItemAt(idx);
        if (!pObj)
        {
            break;
        }

        if (!pObj->GetDead())
        {
            pObj->VGetSaveState(gActiveQuicksaveData.mObjectsStateData);
        }
    }

    map.SaveQuicksaveBlyData(gActiveQuicksaveData.mObjectBlyData);
    gActiveQuicksaveData.mModTimeline = static_cast<const Map&>(map).CaptureModTimeline();
    gActiveQuicksaveData.mCheckpointAtManualSave = gActiveQuicksaveData.mCheckpoint;
    gActiveQuicksaveData.mNamedCheckpointAtManualSave = SaveGame::CaptureNamedCheckpoint();
    gActiveQuicksaveData.mManualSaveIsDeathTarget = true;
}

void QuikSave::LoadManualSave(BaseMap& map, bool onDeath)
{
    if (!map.GetResourceManager().AllowsOddyseeManualQuikSave() || !HasManualSave())
    {
        return;
    }

    if (auto* controller = map.GetResourceManager().ControllerRecording())
    {
        if (onDeath)
            controller->MarkOutcome(ControllerRecording::Outcome::Death);
        else
            controller->PrepareStart(ControllerRecording::Start::QuikLoad);
    }

    map.GetResourceManager().RequestLoadingWait(LoadingIcon::eNow);

    DestroyObjects();
    EventsReset();
    gSkipGameObjectUpdates = true;

    RestoreWorldInfo(gActiveQuicksaveData.mWorldInfo);
    gSwitchStates = gActiveQuicksaveData.mSwitchStates;
    auto& aoMap = static_cast<Map&>(map);
    aoMap.WaitForManualQuikLoadUpdate();
    aoMap.SetPendingRandomState(gActiveQuicksaveData.mRandomState);
    aoMap.RestoreModTimeline(gActiveQuicksaveData.mModTimeline);
    gActiveQuicksaveData.mCheckpoint = gActiveQuicksaveData.mCheckpointAtManualSave;
    SaveGame::RestoreNamedCheckpoint(*gActiveQuicksaveData.mNamedCheckpointAtManualSave);
    gActiveQuicksaveData.mManualSaveIsDeathTarget = true;

    map.mPendingSaveRestore = &gActiveQuicksaveData;
    map.SetActiveCam(
        gActiveQuicksaveData.mWorldInfo.mLevel,
        gActiveQuicksaveData.mWorldInfo.mPath,
        gActiveQuicksaveData.mWorldInfo.mCam,
        CameraSwapEffects::eInstantChange_0,{},
        1);
    map.mForceLoad = 1;
}

// Per-object restore dispatch. Every live object's VGetSaveState() gets
// called generically in DoQuicksave (base class default is a no-op), so
// the only types that actually appear in the stream are the ones that
// override it: Abe, Slig, Scrab, plus the relive_lib GameObjects that
// already implement CreateFromSaveState identically for both engines
// (Grenade, TrapDoor, TimerTrigger, AbilityRing, ThrowableArray). Anything
// else - AO's other enemy/NPC types - doesn't implement VGetSaveState yet,
// so it never writes a record here and there's nothing to restore for it;
// it just comes back however its own VUpdate() naturally spawns it from
// its TLV.
void QuikSave::RestoreBlyData(PendingObjectRestoreData& pSaveData, ResourceManagerWrapper& resMan, BaseMap& map)
{
    static_assert(sizeof(TimedMineSaveState) != sizeof(MovingBombSaveState));
    std::vector<Guid> restoredPlacements;
    std::vector<PossessionFlickerSaveState> flickers;
    s16 looseThrowableCount = 0;
    pSaveData.mObjectsStateData.ReadRewind();
    while (pSaveData.mObjectsStateData.CanRead())
    {
        const SaveStateBase* pSaveStateBase = pSaveData.mObjectsStateData.PeekTmpPtr<SaveStateBase>();
        switch (pSaveStateBase->mType)
        {
            case ReliveTypes::eAbe:
                Abe::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eGameEnderController:
                GameEnderController::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::ePullRingRope:
                PullRingRope::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eSlig:
                Slig::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eSligSpawner:
                SligSpawner::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eScrab:
                Scrab::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eParamite:
                Paramite::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eSlog:
                Slog::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eMudokon:
                Mudokon::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::SlingMud:
                SlingMudokon::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eElum:
                Elum::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eUXB:
                UXB::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eRollingBall:
                RollingBall::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eRollingBallStopper:
                RollingBallStopper::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eRollingBallStopperShaker:
                RollingBallShaker::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eElectricWall:
                ElectricWall::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eTimedMine:
            {
                // AO's moving bomb used this same ID before static mines wrote a record.
                if (pSaveStateBase->mSize == sizeof(MovingBombSaveState))
                {
                    MovingBomb::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                }
                else if (pSaveStateBase->mSize == sizeof(TimedMineSaveState))
                {
                    const auto* mine = pSaveData.mObjectsStateData.ReadTmpPtr<TimedMineSaveState>();
                    if (std::find(restoredPlacements.begin(), restoredPlacements.end(), mine->mTlvId) == restoredPlacements.end()
                        && TimedMine::RestoreArmedSaveState(*mine, resMan, map))
                    {
                        restoredPlacements.push_back(mine->mTlvId);
                    }
                }
                else
                {
                    ALIVE_FATAL("Unexpected Oddysee timed mine record size %u", pSaveStateBase->mSize);
                }
                break;
            }

            case ReliveTypes::eRockSpawner:
                FallingItem::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eMeatSack:
                MeatSack::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eRockSack:
                RockSack::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eInvisibleSwitch:
                InvisibleSwitch::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eSecurityClaw:
                SecurityClaw::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eSecurityOrb:
                SecurityOrb::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eChimeLock:
                ChimeLock::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eBackgroundGlukkon:
                BackgroundGlukkon::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eLever:
                Lever::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eAlarm:
                Alarm::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::ePossessionFlicker:
                flickers.push_back(*pSaveData.mObjectsStateData.ReadTmpPtr<PossessionFlickerSaveState>());
                break;

            case ReliveTypes::eParticleBurst:
                ParticleBurst::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eScreenShake:
                ScreenShake::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eShrykull:
                Shrykull::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eLCDScreen:
                LCDScreen::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eDoorLight:
                DoorLight::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eMeatSaw:
                MeatSaw::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eHoist:
                HoistRocksEffect::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eHoistParticle:
                HoistParticle::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eLiftPoint:
                LiftPoint::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eLiftMover:
                LiftMover::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eBat:
                Bat::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eBeeSwarm:
                BeeSwarm::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eBeeNest:
                BeeNest::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eBeeSwarmHole:
                if (const auto id = BeeSwarmHole::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map); id.IsValid())
                    restoredPlacements.push_back(id);
                break;

            case ReliveTypes::eBellHammer:
                BellHammer::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eZBall:
                ZBall::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eSnoozeParticle:
                SnoozeParticle::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eDove:
                Dove::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eBirdPortal:
                BirdPortal::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eRock:
                looseThrowableCount += Rock::RestoreFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eMeat:
                looseThrowableCount += Meat::RestoreFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eHoney:
                Honey::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eGrenade:
            {
                const auto* grenade = pSaveData.mObjectsStateData.PeekTmpPtr<GrenadeSaveState>();
                if (!grenade->mBlowUpOnCollision)
                {
                    looseThrowableCount += std::max<s16>(1, grenade->mThrowableCount);
                }
                Grenade::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;
            }

            case ReliveTypes::eTrapDoor:
                TrapDoor::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eTimerTrigger:
                TimerTrigger::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eAbilityRing:
                AbilityRing::CreateFromSaveState(pSaveData.mObjectsStateData, resMan, map);
                break;

            case ReliveTypes::eThrowableArray:
                // Inventory is rebuilt from Abe and the successfully restored items.
                pSaveData.mObjectsStateData.SkipRead(pSaveStateBase->mSize);
                break;

            default:
                // Shouldn't happen given the comment above, but don't
                // corrupt the rest of the stream if it ever does.
                pSaveData.mObjectsStateData.SkipRead(pSaveStateBase->mSize);
                break;
        }
    }

    for (const auto& flicker : flickers)
        PossessionFlicker::CreateFromSaveState(flicker, resMan, map);

    looseThrowableCount += gAbe->RestorePreparedThrowable();
    RestoreThrowableInventory(map, looseThrowableCount);
    map.RestoreQuicksaveBlyData(pSaveData.mObjectBlyData);
    // Some authored flags are cleared on save. Retain the placements that
    // already have a live object before the camera constructs the rest.
    for (const auto& id : restoredPlacements)
    {
        map.TLV_Persist(id);
    }

    // Camera loading must not construct a second copy of these restored placements.
    for (s32 index = 0; index < gBaseGameObjects->Size(); ++index)
    {
        auto* object = gBaseGameObjects->ItemAt(index);
        if (object && !object->GetDead())
        {
            switch (object->Type())
            {
                case ReliveTypes::eBeeSwarm:
                    static_cast<BeeSwarm*>(object)->RestoreChaseReference();
                    break;
                case ReliveTypes::eBeeNest:
                    static_cast<BeeNest*>(object)->RestoreChaseReference();
                    break;
                case ReliveTypes::eBat:
                    static_cast<Bat*>(object)->RestoreChaseReference();
                    break;
                case ReliveTypes::eBirdPortal:
                    static_cast<BirdPortal*>(object)->RestoreDoveReferences();
                    break;
                default:
                    break;
            }
        }
        if (object && !object->GetDead() && object->mBaseGameObjectTlvInfo.IsValid()
            && (object->Type() == ReliveTypes::eChimeLock || object->Type() == ReliveTypes::SlingMud
                || object->Type() == ReliveTypes::eHoney || object->Type() == ReliveTypes::eElectricWall
                || object->Type() == ReliveTypes::eRollingBallStopper || object->Type() == ReliveTypes::eBeeNest
                || object->Type() == ReliveTypes::eBat || object->Type() == ReliveTypes::eBirdPortal
                || object->Type() == ReliveTypes::eDove))
        {
            map.TLV_Persist(object->mBaseGameObjectTlvInfo);
        }
    }

    // All saved platforms and riders now exist. Reattach before either can update.
    for (s32 index = 0; index < gBaseAliveGameObjects->Size(); ++index)
    {
        auto* rider = gBaseAliveGameObjects->ItemAt(index);
        if (!rider || rider->GetDead() || !rider->GetRestoredFromQuickSave())
        {
            continue;
        }
        switch (rider->Type())
        {
            case ReliveTypes::eAbe:
            case ReliveTypes::eElum:
            case ReliveTypes::eSlig:
                PlatformBase::RestoreRiderPlatform(*rider);
                break;
            case ReliveTypes::eScrab:
                // Older Scrab snapshots recorded only the collision line and position.
                PlatformBase::RestoreRiderPlatform(*rider, true);
                break;
            default:
                break;
        }
    }
}

void QuikSave::RestoreThrowableInventory(BaseMap& map, s16 looseCount)
{
    const s16 count = std::max<s16>(0, gAbe->field_19C_throwable_count) + looseCount;
    if (gThrowableArray)
    {
        gThrowableArray->mCount = 0;
    }
    if (count > 0)
    {
        LoadRockTypes(map.mCurrentLevel, map.mCurrentPath);
        if (!gThrowableArray)
        {
            relive_new ThrowableArray(map.GetResourceManager(), map);
        }
        gThrowableArray->Add(count);
    }
}

void QuikSave::SaveCheckpoint(BaseMap& map)
{
    auto checkpoint = std::make_shared<RestartPathSnapshot>();
    SaveWorldInfo(checkpoint->mWorldInfo, map);
    checkpoint->mRandomState = CaptureRandomState();
    gAbe->GetSaveState(checkpoint->mAbeState);
    checkpoint->mSwitchStates = gSwitchStates;

    // Abe is restored synchronously during respawn.
    for (s32 idx = 0; idx < gBaseGameObjects->Size(); idx++)
    {
        BaseGameObject* pObj = gBaseGameObjects->ItemAt(idx);
        if (!pObj)
        {
            break;
        }

        if (!pObj->GetDead() && pObj != gAbe)
        {
            pObj->VGetSaveState(checkpoint->mObjectData.mObjectsStateData);
        }
    }

    map.SaveQuicksaveBlyData(checkpoint->mObjectData.mObjectBlyData);
    checkpoint->mModTimeline = static_cast<const Map&>(map).CaptureModTimeline();
    gActiveQuicksaveData.mCheckpoint = std::move(checkpoint);
    // The latest checkpoint becomes the death target while F6 can still
    // return to the position explicitly saved by the player.
    gActiveQuicksaveData.mManualSaveIsDeathTarget = false;
}

void QuikSave::RestartPath(BaseMap& map)
{
    if (!HasCheckpoint())
    {
        return;
    }
    if (auto* controller = map.GetResourceManager().ControllerRecording())
    {
        controller->PrepareStart(ControllerRecording::Start::RestartPath);
    }
    ClearManualSave();
    map.GetResourceManager().RequestLoadingWait(LoadingIcon::eNow);
    EventsReset();
    RestoreCheckpoint(map.GetResourceManager(), map);
}

void QuikSave::RestoreCheckpoint(ResourceManagerWrapper& resMan, BaseMap& map)
{
    if (!HasCheckpoint())
    {
        return;
    }

    // Destroy everything except objects that opt out (Abe included - see
    // Abe's constructor) so the deferred restore below recreates the rest
    // fresh from the checkpoint snapshot instead of leaving stale/dead
    // instances (e.g. an already-exploded bomb) sitting around forever.
    DestroyObjects();
    gSkipGameObjectUpdates = true;

    auto& checkpoint = *gActiveQuicksaveData.mCheckpoint;
    gSwitchStates = checkpoint.mSwitchStates;
    Abe::CreateFromSaveState(checkpoint.mAbeState, resMan, map);
    RestoreWorldInfo(checkpoint.mWorldInfo);
    auto& aoMap = static_cast<Map&>(map);
    aoMap.RestoreModTimeline(checkpoint.mModTimeline);
    aoMap.SetPendingRandomState(checkpoint.mRandomState);

    map.mPendingSaveRestore = &checkpoint.mObjectData;
    map.SetActiveCam(
        checkpoint.mWorldInfo.mLevel,
        checkpoint.mWorldInfo.mPath,
        checkpoint.mWorldInfo.mCam,
        CameraSwapEffects::eInstantChange_0,{},
        1);
    map.mForceLoad = 1;
}

} // namespace AO
