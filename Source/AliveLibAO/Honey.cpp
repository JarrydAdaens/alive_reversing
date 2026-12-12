#include "stdafx_ao.h"
#include "Honey.hpp"
#include "../AliveLibAE/stdlib.hpp"
#include "Path.hpp"
#include "Map.hpp"
#include "../relive_lib/SaveStateBase.hpp"
#include "../relive_lib/SerializedObjectData.hpp"

namespace AO {

void Honey::VUpdate()
{
    // Empty
}

Honey::Honey(FP xpos, FP ypos, ResourceManagerWrapper& resMan, BaseMap& map)
    : BaseAnimatedWithPhysicsGameObject(0, resMan, map)
{
    SetType(ReliveTypes::eHoney);

    mRGB.SetRGB(128, 128, 128);

    mLoadedAnims.push_back(resMan.LoadAnimation(AnimId::Honey));
    Animation_Init(GetAnimRes(AnimId::Honey));

    mYPos = ypos;
    mXPos = xpos;
}

void Honey::VScreenChanged()
{
    SetDead(true);
    mMap.TLV_Reset(mTlvInfo);
}

namespace {

struct HoneySaveState final : SaveStateBase
{
    HoneySaveState() : SaveStateBase(ReliveTypes::eHoney, sizeof(*this)) {}
    FP mX = {};
    FP mY = {};
    Guid mPlacement = {};
};

} // namespace

void Honey::VGetSaveState(SerializedObjectData& buffer)
{
    HoneySaveState state;
    state.mX = mXPos;
    state.mY = mYPos;
    state.mPlacement = mTlvInfo;
    buffer.Write(state);
}

void Honey::CreateFromSaveState(SerializedObjectData& buffer, ResourceManagerWrapper& resMan, BaseMap& map)
{
    const auto* state = buffer.ReadTmpPtr<HoneySaveState>();
    if (auto* honey = relive_new Honey(state->mX, state->mY, resMan, map))
    {
        honey->mTlvInfo = state->mPlacement;
        honey->mBaseGameObjectTlvInfo = state->mPlacement;
    }
}

} // namespace AO
