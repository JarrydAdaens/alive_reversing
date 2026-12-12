#include "stdafx.h"
#include "RollingBallStopper.hpp"
#include "../SaveStateBase.hpp"
#include "../SerializedObjectData.hpp"
#include "../SwitchStates.hpp"
#include "../Collisions.hpp"
#include "Sfx.hpp"
#include "../Grid.hpp"
#include "../FixedPoint.hpp"
#include "../GameType.hpp"
#include "BaseMap.hpp"

// NOTE: this is the AO code and hasn't been compared since it's unused in original AE levels

RollingBallStopper::RollingBallStopper(relive::Path_RollingBallStopper* pTlv, const Guid& tlvId, ResourceManagerWrapper& resMan, BaseMap& map)
    : ::BaseAliveGameObject(0, resMan, map)
{
    SetType(ReliveTypes::eRollingBallStopper);
    mBaseGameObjectTlvInfo = tlvId;
    
    mLoadedAnims.push_back(mResMan.LoadAnimation(AnimId::Stone_Ball_Stopper));
    Animation_Init(GetAnimRes(AnimId::Stone_Ball_Stopper));

    GetAnimation().SetRenderLayer(Layer::eLayer_FG1_37);

    mStopperSwitchId = pTlv->mStopperSwitchId;

    if (pTlv->mScale == relive::reliveScale::eHalf)
    {
        SetSpriteScale(FP_FromDouble(0.5));
        SetScale(Scale::Bg);
    }

    mBallSwitchId = pTlv->mBallSwitchId;

    if (pTlv->mStopDirection == relive::reliveXDirection::eLeft)
    {
        GetAnimation().SetFlipX(true);
    }

    mXPos = FP_FromInteger(pTlv->mTopLeftX);
    mYPos = FP_FromInteger(pTlv->mTopLeftY);

    mVelX = GetAnimation().GetFlipX() ? FP_FromInteger(22) : FP_FromInteger(-22);
    mVelY = FP_FromInteger(0);

    mTlvInfo = tlvId;

    const bool isOddysee = GetGameType() == GameType::eAo;
    // The release switch is part of the saved timeline. The map marker can
    // still describe a stopper that moved in a later attempt.
    const bool alreadyReleased = isOddysee ? SwitchStates_Get(mBallSwitchId) : pTlv->mTlvSpecificMeaning != 0;
    if (alreadyReleased)
    {
        mYPos += GetSpriteScale() * FP_FromInteger(70);
        if (GetAnimation().GetFlipX())
        {
            mState = States::eMovingDone;
            mXPos += GetSpriteScale() * FP_FromInteger(35);
        }
        else
        {
            mState = States::eMovingDone;
            mXPos -= GetSpriteScale() * FP_FromInteger(35);
        }
    }
    else if (!isOddysee)
    {
        mState = States::eWaitForTrigger;
        SwitchStates_Set(pTlv->mBallSwitchId, 0);
        SwitchStates_Set(pTlv->mStopperSwitchId, 0);
    }

    const auto oldXPos = mXPos;
    MapFollowMe(true);
    mXPos = oldXPos;

    if (isOddysee && alreadyReleased)
    {
        return;
    }

    FP lineXPos = {};
    if (GetAnimation().GetFlipX())
    {
        lineXPos = (ScaleToGridSize(GetSpriteScale()) / FP_FromInteger(2)) + FP_NoFractional(oldXPos);
    }
    else
    {
        lineXPos = FP_NoFractional(oldXPos) - (ScaleToGridSize(GetSpriteScale()) / FP_FromInteger(2));
    }

    const auto x1 = FP_GetExponent(lineXPos);
    const auto y1 = FP_GetExponent(mYPos);
    if (GetSpriteScale() == FP_FromInteger(1))
    {
        mCollisionLine = gCollisions->Add_Dynamic_Collision_Line(x1, y1 - 70, x1, y1, eLineTypes::eWallLeft_1);
    }
    else
    {
        mCollisionLine = gCollisions->Add_Dynamic_Collision_Line(x1, y1 - 35, x1, y1, eLineTypes::eBackgroundWallLeft_5);
    }
}

RollingBallStopper::~RollingBallStopper()
{
    if (mState != States::eWaitForTrigger)
    {
        mMap.TLV_Reset(mTlvInfo, 1);
    }
    else
    {
        mMap.TLV_Reset(mTlvInfo, 0);
    }

    if (mCollisionLine)
    {
        Rect_Clear(&mCollisionLine->mRect);
    }
}

void RollingBallStopper::VScreenChanged()
{
    if (mState == States::eMoveStopper)
    {
        SwitchStates_Set(mBallSwitchId, 1);
    }
    SetDead(true);
}

void RollingBallStopper::VUpdate()
{
    switch (mState)
    {
        case States::eWaitForTrigger:
            if (SwitchStates_Get(mStopperSwitchId))
            {
                Rect_Clear(&mCollisionLine->mRect);
                mCollisionLine = nullptr;
                mState = States::eMoveStopper;
                SFX_Play_Pitch(relive::SoundEffects::PickupItem, 100, -2400);
                SFX_Play_Pitch(relive::SoundEffects::LiftStop, 80, -800);
            }
            break;

        case States::eMoveStopper:
            mVelY += (GetSpriteScale() * FP_FromInteger(25));
            if (mVelY <= (GetSpriteScale() * FP_FromInteger(70)))
            {
                mXPos += mVelX;
                mYPos += (GetSpriteScale() * FP_FromInteger(25));
            }
            else
            {
                mState = States::eMovingDone;
                SwitchStates_Set(mBallSwitchId, 1);
            }
            break;
    }
}

namespace {
struct StopperSaveState final : SaveStateBase
{
    StopperSaveState() : SaveStateBase(ReliveTypes::eRollingBallStopper, sizeof(*this)) {}
    Guid mPlacement = {};
    FP_Point mPosition = {};
    FP_Point mVelocity = {};
    RollingBallStopper::States mState = RollingBallStopper::States::eWaitForTrigger;
};
}

void RollingBallStopper::VGetSaveState(SerializedObjectData& buffer)
{
    if (GetGameType() != GameType::eAo)
        return;
    StopperSaveState state;
    state.mPlacement = mTlvInfo;
    state.mPosition = {mXPos, mYPos};
    state.mVelocity = {mVelX, mVelY};
    state.mState = mState;
    buffer.Write(state);
}

void RollingBallStopper::CreateFromSaveState(SerializedObjectData& buffer, ResourceManagerWrapper& resMan, BaseMap& map)
{
    const auto* state = buffer.ReadTmpPtr<StopperSaveState>();
    auto* tlv = map.TLV_From_Offset_Lvl_Cam(state->mPlacement)
                    .GetTlvChecked<relive::Path_RollingBallStopper>(ReliveTypes::eRollingBallStopper);
    if (auto* stopper = relive_new RollingBallStopper(tlv, state->mPlacement, resMan, map))
    {
        stopper->mXPos = state->mPosition.x;
        stopper->mYPos = state->mPosition.y;
        stopper->mVelX = state->mVelocity.x;
        stopper->mVelY = state->mVelocity.y;
        stopper->mState = state->mState;
        if (stopper->mCollisionLine && state->mState != States::eWaitForTrigger)
        {
            Rect_Clear(&stopper->mCollisionLine->mRect);
            stopper->mCollisionLine = nullptr;
        }
    }
}
