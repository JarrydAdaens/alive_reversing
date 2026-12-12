#include "stdafx.h"
#include "RollingBallShaker.hpp"
#include "../SaveStateBase.hpp"
#include "../SerializedObjectData.hpp"
#include "../Function.hpp"
#include "../PsxDisplay.hpp"
#include "../Primitives.hpp"
#include "../GameType.hpp"
#include "BaseAnimatedWithPhysicsGameObject.hpp"

// NOTE: this is the AO code and hasn't been compared since it's unused in original AE levels

const static PSX_Pos16 sRollingBallShakerScreenOffsets[18] = {
    {1, 0},
    {0, 0},
    {-1, 1},
    {0, 0},
    {-1, -1},
    {0, 0},
    {1, -1},
    {0, 0},
    {0, 1},
    {0, 0},
    {1, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {-1, -1},
    {0, 0},
    {0, -1},
    {0, 0}};

RollingBallShaker::RollingBallShaker(ResourceManagerWrapper& resMan, BaseMap& map)
    : BaseGameObject(true, 0, resMan, map)
{
    SetDrawable(true);

    SetType(ReliveTypes::eRollingBallStopperShaker);
    mBaseGameObjectTlvInfo = mBaseGameObjectId;
    mShakeTableIdx = 0;
    mStopShaking = false; // Set externally
    gObjListDrawables->Push_Back(this);
}

RollingBallShaker::~RollingBallShaker()
{
    gObjListDrawables->Remove_Item(this);
}

void RollingBallShaker::VUpdate()
{
    mShakeTableIdx++;

    if (mShakeTableIdx >= ALIVE_COUNTOF(sRollingBallShakerScreenOffsets))
    {
        mShakeTableIdx = 0;
    }
}

void RollingBallShaker::VRender(OrderingTable& ot)
{
    if (mStopShaking)
    {
        // Unshake the screen
        mPrimScreenOffset.SetOffset(0, 0);
        ot.Add(Layer::eLayer_0, &mPrimScreenOffset);

        // Kill yourself
        SetDead(true);
    }
    else
    {
        mPrimScreenOffset.SetOffset(sRollingBallShakerScreenOffsets[mShakeTableIdx].x, sRollingBallShakerScreenOffsets[mShakeTableIdx].y);
        ot.Add(Layer::eLayer_0, &mPrimScreenOffset);
    }
}

namespace {
struct ShakerSaveState final : SaveStateBase
{
    ShakerSaveState() : SaveStateBase(ReliveTypes::eRollingBallStopperShaker, sizeof(*this)) {}
    Guid mSnapshotId = {};
    s16 mShakeTableIdx = 0;
    bool mStopShaking = false;
};
}

void RollingBallShaker::VGetSaveState(SerializedObjectData& buffer)
{
    if (GetGameType() != GameType::eAo)
        return;
    ShakerSaveState state;
    state.mSnapshotId = mBaseGameObjectTlvInfo;
    state.mShakeTableIdx = mShakeTableIdx;
    state.mStopShaking = mStopShaking;
    buffer.Write(state);
}

void RollingBallShaker::CreateFromSaveState(SerializedObjectData& buffer, ResourceManagerWrapper& resMan, BaseMap& map)
{
    const auto* state = buffer.ReadTmpPtr<ShakerSaveState>();
    if (auto* shaker = relive_new RollingBallShaker(resMan, map))
    {
        shaker->mBaseGameObjectTlvInfo = state->mSnapshotId;
        shaker->mShakeTableIdx = state->mShakeTableIdx;
        shaker->mStopShaking = state->mStopShaking;
    }
}
