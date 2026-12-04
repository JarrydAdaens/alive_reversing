#pragma once

#include "../relive_lib/GameObjects/BaseGameObject.hpp"
#include "../relive_lib/GameObjects/BaseAliveGameObject.hpp"
#include "../relive_lib/Animation.hpp"
#include "../SaveStateBase.hpp"

struct TimedMineSaveState final : SaveStateBase
{
    TimedMineSaveState()
        : SaveStateBase(ReliveTypes::eTimedMine, sizeof(*this))
    { }

    Guid mTlvId;
    FP mX{};
    FP mY{};
    u32 mExplosionTimer = 0;
    u32 mLastTickFrame = 0;
    u32 mTickInterval = 0;
    s32 mBodyFrame = 0;
    u32 mBodyFrameCounter = 0;
    s32 mFlashFrame = 0;
    u32 mFlashFrameCounter = 0;
};

namespace relive
{
    struct Path_TimedMine;
}

class TimedMine final : public BaseAliveGameObject
{
public:
    TimedMine(relive::Path_TimedMine* pTlv, const Guid& tlvId, ResourceManagerWrapper& resMan, BaseMap& map);
    ~TimedMine();

    void LoadAnimations();

    virtual void VUpdate() override;
    virtual void VRender(OrderingTable& ot) override;
    virtual void VScreenChanged() override;
    virtual bool VTakeDamage(BaseGameObject* pFrom) override;
    virtual void VOnThrowableHit(BaseGameObject* pFrom) override;
    virtual void VOnAbeInteraction() override;
    virtual void VGetSaveState(SerializedObjectData& pSaveBuffer) override;

    static bool RestoreArmedSaveState(const TimedMineSaveState& state, ResourceManagerWrapper& resMan, BaseMap& map);

private:
    void StickToLiftPoint();
    void InitTickAnimation();
    void UpdateCollectionRect();
public:
    bool mSlappedMine = false;
    u16 mTicksUntilExplosion = 0;
    Guid mTlvInfo;
    u32 mExplosionTimer = 0;
    Animation mTickAnim = {};
    u32 mOldGnFrame = 0;
    u32 mSingleTickTimer = 0;
    bool mStickToLiftPoint = false;
};
