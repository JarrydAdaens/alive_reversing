#pragma once

#include "../relive_lib/QuikSaveTypes.hpp"
#include "../relive_lib/SwitchStates.hpp"
#include "Abe.hpp"
#include "ModTimeline.hpp"
#include "QuikSaveRandomState.hpp"

class BaseMap;
class ResourceManagerWrapper;

namespace AO {

struct NamedCheckpoint;

struct RestartPathSnapshot final
{
    QuicksaveWorldInfoBase mWorldInfo;
    QuikSaveRandomState mRandomState;
    AbeSaveState mAbeState;
    SwitchStates mSwitchStates;
    PendingObjectRestoreData mObjectData;
    ModTimeline mModTimeline;
};

// The in-memory AO slot shares the TLV and world containers with Exoddus.
// Its object records and capture of the simulation state are AO-specific.
struct Quicksave final : PendingObjectRestoreData
{
    // The manual QuikSave has its own slot. Its object stream includes Abe.
    QuicksaveWorldInfoBase mWorldInfo;
    QuikSaveRandomState mRandomState;
    SwitchStates mSwitchStates;
    ModTimeline mModTimeline;
    bool mManualSaveIsDeathTarget = false;

    // Each checkpoint is captured once. A manual save keeps its original
    // checkpoint alive while subsequent continue points replace the active one.
    std::shared_ptr<RestartPathSnapshot> mCheckpoint;
    std::shared_ptr<RestartPathSnapshot> mCheckpointAtManualSave;
    std::shared_ptr<const NamedCheckpoint> mNamedCheckpointAtManualSave;
};

class QuikSave final
{
public:
    static bool CanUseQuikSave(const BaseMap& map);
    static bool HasManualSave();
    static bool ShouldLoadManualSaveOnDeath();
    static bool HasCheckpoint();
    static void ClearSession();
    static void DoQuicksave(BaseMap& map);
    static void LoadManualSave(BaseMap& map, bool onDeath = false);
    static void SaveWorldInfo(QuicksaveWorldInfoBase& pInfo, BaseMap& map);
    static void RestoreWorldInfo(const QuicksaveWorldInfoBase& pInfo);
    static void RestoreRandomState(const QuikSaveRandomState& state);

    // Deferred restore consumed by GoTo_Camera() via BaseMap::mPendingSaveRestore.
    // Restores saved objects and TLV flags before the camera loads new objects.
    static void RestoreBlyData(PendingObjectRestoreData& pSaveData, ResourceManagerWrapper& resMan, BaseMap& map);
    static void RestoreThrowableInventory(BaseMap& map, s16 looseCount = 0);

    // Checkpoint snapshot and respawn.
    static void SaveCheckpoint(BaseMap& map);
    static void RestoreCheckpoint(ResourceManagerWrapper& resMan, BaseMap& map);
    static void RestartPath(BaseMap& map);

private:
    static void ClearManualSave();

public:
    static Quicksave gActiveQuicksaveData;
};

} // namespace AO
