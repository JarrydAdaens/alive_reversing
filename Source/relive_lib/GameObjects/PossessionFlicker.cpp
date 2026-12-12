#include "stdafx.h"
#include "PossessionFlicker.hpp"
#include "../GameType.hpp"
#include "../SerializedObjectData.hpp"
#include "../../AliveLibAO/Abe.hpp"
#include "../relive_lib/GameObjects/BaseAliveGameObject.hpp"
#include "../relive_lib/ObjectIds.hpp"
#include "../relive_lib/Function.hpp"

PossessionFlicker::PossessionFlicker(BaseAliveGameObject* pToApplyFlicker, s32 duration, s32 r, s32 g, s32 b, ResourceManagerWrapper& resMan, BaseMap& map)
 : BaseGameObject(true, 0, resMan, map)
{
    SetType(ReliveTypes::ePossessionFlicker);
    mTargetObjId = pToApplyFlicker->mBaseGameObjectId;

    // Check if another PossessionFlicker is already applying flicker to pToApplyFlicker
    for (s32 i = 0; i < gBaseGameObjects->Size(); i++)
    {
        BaseGameObject* pObj = gBaseGameObjects->ItemAt(i);
        if (!pObj)
        {
            break;
        }

        if (pObj != this && pObj->Type() == ReliveTypes::ePossessionFlicker && static_cast<PossessionFlicker*>(pObj)->ObjectId() == mTargetObjId)
        {
            // It is so don't store the id as the first update will destroy this object
            mTargetObjId = Guid{};
            return;
        }
    }

    mNewRed = static_cast<s16>(r);
    mNewGreen = static_cast<s16>(g);
    mNewBlue = static_cast<s16>(b);

    mOldRed = pToApplyFlicker->mRGB.r;
    mOldGreen = pToApplyFlicker->mRGB.g;
    mOldBlue = pToApplyFlicker->mRGB.b;

    pToApplyFlicker->GetAnimation().SetBlendMode(relive::TBlendModes::eBlend_1);

    mTimeToFlicker = duration + sGnFrame;
}

PossessionFlicker::~PossessionFlicker()
{
    // Restore the original non flickering colour
    BaseAnimatedWithPhysicsGameObject* pToApplyFlicker = static_cast<BaseAnimatedWithPhysicsGameObject*>(sObjectIds.Find_Impl(mTargetObjId));
    if (pToApplyFlicker)
    {
        pToApplyFlicker->GetAnimation().SetBlendMode(relive::TBlendModes::eBlend_0);
        pToApplyFlicker->mRGB.SetRGB(mOldRed, mOldGreen, mOldBlue);
    }
}

const Guid& PossessionFlicker::ObjectId() const
{
    return mTargetObjId;
}

void PossessionFlicker::VScreenChanged()
{
    if (!sObjectIds.Find_Impl(mTargetObjId))
    {
        mTargetObjId = {};
        SetDead(true);
    }
}

void PossessionFlicker::VUpdate()
{
    BaseAnimatedWithPhysicsGameObject* pToApplyFlicker = static_cast<BaseAnimatedWithPhysicsGameObject*>(sObjectIds.Find_Impl(mTargetObjId));
    if (!pToApplyFlicker || static_cast<s32>(sGnFrame) > mTimeToFlicker)
    {
        SetDead(true);
        return;
    }

    if (sGnFrame % 2)
    {
        // Flicker to original colour
        pToApplyFlicker->mRGB.SetRGB(mNewRed, mNewGreen, mNewBlue);
    }
    else
    {
        // Flicker to new colour
        pToApplyFlicker->mRGB.SetRGB(mOldRed, mOldGreen, mOldBlue);
    }
}

void PossessionFlicker::VGetSaveState(SerializedObjectData& buffer)
{
    if (GetGameType() != GameType::eAo)
        return;
    const auto* target = sObjectIds.Find_Impl(mTargetObjId);
    if (!target || target->GetDead() || (target != AO::gAbe && !target->mBaseGameObjectTlvInfo.IsValid()))
        return;
    PossessionFlickerSaveState state;
    state.mTarget = target->mBaseGameObjectTlvInfo;
    state.mTargetIsAbe = target == AO::gAbe;
    state.mEndFrame = mTimeToFlicker;
    state.mOldRed = mOldRed;
    state.mOldGreen = mOldGreen;
    state.mOldBlue = mOldBlue;
    state.mNewRed = mNewRed;
    state.mNewGreen = mNewGreen;
    state.mNewBlue = mNewBlue;
    buffer.Write(state);
}

void PossessionFlicker::CreateFromSaveState(const PossessionFlickerSaveState& state, ResourceManagerWrapper& resMan, BaseMap& map)
{
    auto* object = state.mTargetIsAbe ? AO::gAbe : sObjectIds.Find_Impl(RefreshId(state.mTarget));
    if (!object || object->GetDead() || !object->GetIsBaseAliveGameObject())
        return;
    auto* target = static_cast<BaseAliveGameObject*>(object);
    if (auto* flicker = relive_new PossessionFlicker(target, 0, state.mNewRed, state.mNewGreen, state.mNewBlue, resMan, map))
    {
        flicker->mTimeToFlicker = state.mEndFrame;
        flicker->mOldRed = state.mOldRed;
        flicker->mOldGreen = state.mOldGreen;
        flicker->mOldBlue = state.mOldBlue;
    }
}
