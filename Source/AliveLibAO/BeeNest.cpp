#include "stdafx_ao.h"
#include "../relive_lib/Function.hpp"
#include "BeeNest.hpp"
#include "BeeSwarm.hpp"
#include "../AliveLibAE/stdlib.hpp"
#include "../relive_lib/SwitchStates.hpp"
#include "Abe.hpp"
#include "Path.hpp"
#include "../relive_lib/ObjectIds.hpp"
#include "../relive_lib/SerializedObjectData.hpp"
#include "Map.hpp"

namespace AO {

BeeNest::BeeNest(relive::Path_BeeNest* pTlv, const Guid& tlvId, ResourceManagerWrapper& resMan, BaseMap& map, bool spawnIdleSwarm)
    : BaseGameObject(true, 0, resMan, map)
{
    SetType(ReliveTypes::eBeeNest);

    mTlvInfo = tlvId;
    mBaseGameObjectTlvInfo = tlvId;

    mSwarmSize = pTlv->mSwarmSize;

    mSwitchId = pTlv->mSwitchId;

    mBeeSwarmX = FP_FromInteger(pTlv->mTopLeftX);
    mBeeSwarmY = FP_FromInteger(pTlv->mTopLeftY);

    mTotalChaseTime = pTlv->mChaseTime;
    mSpeed = FP_FromRaw(pTlv->mSpeed << 8);

    mState = BeeNestStates::eWaitForTrigger_0;

    // The "idle" swarm that hovers around the nest
    if (spawnIdleSwarm)
    {
        relive_new BeeSwarm(mBeeSwarmX, mBeeSwarmY, FP_FromInteger(0), pTlv->mBeesAmount, 0, resMan, map);
    }
}

BeeNest::~BeeNest()
{

}

void BeeNest::VScreenChanged()
{
    if (mMap.LevelChanged() || mMap.PathChanged() || !mBeeSwarm.IsValid())
    {
        mMap.TLV_Reset(mTlvInfo);
        mBeeSwarm = Guid{};
        SetDead(true);
    }
}

void BeeNest::RestoreChaseReference()
{
    mBeeSwarm = RefreshId(mBeeSwarm);
}

void BeeNest::VUpdate()
{
    switch (mState)
    {
        case BeeNestStates::eWaitForTrigger_0:
            if (SwitchStates_Get(mSwitchId))
            {
                auto pBeeSwarm = relive_new BeeSwarm(
                    mBeeSwarmX,
                    mBeeSwarmY,
                    mSpeed,
                    mSwarmSize,
                    mTotalChaseTime,
                    mResMan, mMap);

                mBeeSwarm = pBeeSwarm->mBaseGameObjectId;
                if (pBeeSwarm)
                {
                    pBeeSwarm->Chase(gAbe);
                    mState = BeeNestStates::eResetIfDead_1;
                }
            }
            break;

        case BeeNestStates::eResetIfDead_1:
        {
            auto pBeeSwarm = sObjectIds.Find(mBeeSwarm, ReliveTypes::eBeeSwarm);
            if (!pBeeSwarm || pBeeSwarm->GetDead())
            {
                mState = BeeNestStates::eWaitForTrigger_0;
                mBeeSwarm = Guid{};
                SwitchStates_Set(mSwitchId, 0);
            }
            break;
        }

        default:
            break;
    }
}

void BeeNest::VGetSaveState(SerializedObjectData& pSaveBuffer)
{
    BeeNestSaveState data = {};

    data.mTlvInfo = mTlvInfo;
    data.mState = mState;
    if (const auto* swarm = sObjectIds.Find(mBeeSwarm, ReliveTypes::eBeeSwarm); swarm && !swarm->GetDead())
        data.mChaseSwarm = swarm->mBaseGameObjectTlvInfo;

    pSaveBuffer.Write(data);
}

void BeeNest::CreateFromSaveState(SerializedObjectData& pBuffer, ResourceManagerWrapper& resMan, BaseMap& map)
{
    const auto pState = pBuffer.ReadTmpPtr<BeeNestSaveState>();
    auto tlvIterator = map.TLV_From_Offset_Lvl_Cam(pState->mTlvInfo);
    auto pTlv = tlvIterator.GetTlvChecked<relive::Path_BeeNest>(ReliveTypes::eBeeNest);

    if (auto* nest = relive_new BeeNest(pTlv, pState->mTlvInfo, resMan, map, false))
    {
        nest->mState = pState->mState;
        nest->mBeeSwarm = pState->mChaseSwarm;
    }
}

} // namespace AO
