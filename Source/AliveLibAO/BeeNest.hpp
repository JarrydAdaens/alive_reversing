#pragma once

#include "../relive_lib/GameObjects/BaseGameObject.hpp"
#include "../relive_lib/FixedPoint.hpp"
#include "../relive_lib/SaveStateBase.hpp"

class SerializedObjectData;
enum class EReliveLevelIds : s16;

namespace relive
{
    struct Path_BeeNest;
}

namespace AO {

enum class BeeNestStates : u16
{
    eWaitForTrigger_0,
    eResetIfDead_1
};

class BeeSwarm;

class BeeNest final : public ::BaseGameObject
{
public:
    BeeNest(relive::Path_BeeNest* pTlv, const Guid& tlvId, ResourceManagerWrapper& resMan, BaseMap& map, bool spawnIdleSwarm = true);
    ~BeeNest();

    virtual void VScreenChanged() override;
    virtual void VUpdate() override;
    void RestoreChaseReference();

    FP mBeeSwarmX = {};
    FP mBeeSwarmY = {};
    Guid mTlvInfo;
    u16 mSwitchId = 0;
    s16 mSwarmSize = 0;
    u16 mTotalChaseTime = 0;
    BeeNestStates mState = BeeNestStates::eWaitForTrigger_0;
    FP mSpeed = {};
    Guid mBeeSwarm = {};

    virtual void VGetSaveState(SerializedObjectData& pSaveBuffer) override;
    static void CreateFromSaveState(SerializedObjectData& pBuffer, ResourceManagerWrapper& resMan, BaseMap& map);
};

struct BeeNestSaveState final : public SaveStateBase
{
    BeeNestSaveState()
        : SaveStateBase(ReliveTypes::eBeeNest, sizeof(*this))
    { }
    Guid mTlvInfo;
    Guid mChaseSwarm = {};
    BeeNestStates mState = BeeNestStates::eWaitForTrigger_0;
};

} // namespace AO
