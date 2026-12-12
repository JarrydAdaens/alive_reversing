#include "stdafx_ao.h"
#include "../relive_lib/Function.hpp"
#include "Meat.hpp"
#include "ThrowableSaveState.hpp"
#include "../AliveLibAE/stdlib.hpp"
#include "../relive_lib/Shadow.hpp"
#include "Engine.hpp"
#include "../relive_lib/GameObjects/ThrowableArray.hpp"
#include "Abe.hpp"
#include "Sfx.hpp"
#include "Math.hpp"
#include "../relive_lib/Events.hpp"
#include "../relive_lib/GameObjects/PlatformBase.hpp"
#include "../relive_lib/Collisions.hpp"
#include "../relive_lib/GameObjects/BaseThrowable.hpp"
#include "../relive_lib/Engine.hpp"
#include "../relive_lib/GameObjects/Particle.hpp"
#include "../relive_lib/Grid.hpp"
#include "PathData.hpp"
#include "../relive_lib/ObjectIds.hpp"
#include "../relive_lib/FixedPoint.hpp"
#include "Path.hpp"
#include "Map.hpp"

namespace AO {

void Meat::VScreenChanged()
{
    if (mMap.PathChanged() || mMap.LevelChanged())
    {
        SetDead(true);
    }
}

Meat::~Meat()
{
    if (!mBaseThrowableDead)
    {
        if (gThrowableArray)
        {
            gThrowableArray->Remove(mBaseThrowableCount >= 1 ? mBaseThrowableCount : 1);
        }
    }
}

void Meat::VThrow(FP velX, FP velY)
{
    GetAnimation().SetRender(true);

    mVelX = velX;
    mVelY = velY;

    if (mBaseThrowableCount == 0)
    {
        mState = 2;
    }
    else
    {
        mState = 1;
    }
}

bool Meat::VCanThrow()
{
    return mState == 2;
}

bool Meat::VCanEatMe()
{
    return mState != 0;
}

bool Meat::VIsFalling()
{
    return mState == 5;
}

void Meat::VTimeToExplodeRandom()
{
    // Empty
}

void Meat::InTheAir()
{
    mPreviousXPos = mXPos;
    mPreviousYPos = mYPos;

    if (mVelY < FP_FromInteger(18))
    {
        mVelY += FP_FromInteger(1);
    }

    mXPos += mVelX;
    mYPos += mVelY;

    u16 result = 0;
    const FP xVoidSkip = CamX_VoidSkipper(mXPos, mVelX, 8, &result);
    mXPos = xVoidSkip;

    if (result)
    {
        mPreviousXPos = xVoidSkip - mVelX;
    }

    const FP yVoidSkip = CamY_VoidSkipper(mYPos, mVelY, 8, &result);
    mYPos = yVoidSkip;

    if (result)
    {
        mPreviousYPos = yVoidSkip - mVelY;
    }

    FP hitX = {};
    FP hitY = {};

    const s16 CollisionRaycast = gCollisions->Raycast(
        mPreviousXPos,
        mPreviousYPos,
        xVoidSkip,
        yVoidSkip,
        &mPathLine,
        &hitX,
        &hitY,
        GetSpriteScale() == FP_FromInteger(1) ? kFgWallsOrFloor : kBgWallsOrFloor) ? 1 : 0;


    if (CollisionRaycast == 1)
    {
        switch (mPathLine->mLineType)
        {
            case eLineTypes::eFloor_0:
            case eLineTypes::eBackgroundFloor_4:
            case eLineTypes::eDynamicCollision_32:
            case eLineTypes::eBackgroundDynamicCollision_36:
                if (mVelY > FP_FromInteger(0))
                {
                    mState = 3;

                    mXPos = FP_FromInteger(SnapToXGrid_AO(GetSpriteScale(), FP_GetExponent(hitX)));
                    mYPos = hitY;

                    mVelY = FP_FromInteger(0);
                    mVelX = FP_FromInteger(0);

                    SFX_Play_Pitch(relive::SoundEffects::MeatBounce, 0, -650);
                    EventBroadcast(Event::kEventNoise, this);
                    EventBroadcast(Event::kEventSuspiciousNoise, this);
                    AddToPlatform();
                }
                break;

            case eLineTypes::eWallLeft_1:
            case eLineTypes::eBackgroundWallLeft_5:
                if (mVelX >= FP_FromInteger(0))
                {
                    mPathLine = nullptr;
                    break;
                }

                mVelX = (-mVelX / FP_FromInteger(2));

                SFX_Play_Pitch(relive::SoundEffects::MeatBounce, 0, -650);
                EventBroadcast(Event::kEventNoise, this);
                EventBroadcast(Event::kEventSuspiciousNoise, this);

                if (mVelY >= FP_FromInteger(0))
                {
                    mPathLine = nullptr;
                    break;
                }

                mVelY = FP_FromInteger(0);
                mPathLine = nullptr;
                break;

            case eLineTypes::eWallRight_2:
            case eLineTypes::eBackgroundWallRight_6:
                if (mVelX > FP_FromInteger(0))
                {
                    mVelX = (-mVelX / FP_FromInteger(4));

                    SFX_Play_Pitch(relive::SoundEffects::MeatBounce, 0, -650);
                    EventBroadcast(Event::kEventNoise, this);
                    EventBroadcast(Event::kEventSuspiciousNoise, this);

                    if (mVelY < FP_FromInteger(0))
                    {
                        mVelY = FP_FromInteger(0);
                    }
                }

                mPathLine = nullptr;
                break;

            default:
                return;
        }
    }
}

void Meat::VUpdate()
{
    if (GetRestoredFromQuickSave())
    {
        SetRestoredFromQuickSave(false);
        PlatformBase::RestoreRiderPlatform(*this);
        mPathLine = BaseAliveGameObjectCollisionLine;
        if (BaseAliveGameObjectCollisionLineType != -1)
        {
            FP hitX = {}, hitY = {};
            gCollisions->Raycast(mXPos, mYPos - FP_FromInteger(2), mXPos, mYPos + FP_FromInteger(2),
                                 &mPathLine, &hitX, &hitY,
                                 CollisionMask(static_cast<eLineTypes>(BaseAliveGameObjectCollisionLineType)));
            BaseAliveGameObjectCollisionLineType = -1;
        }
        if (!mPathLine && mState == 3)
        {
            mState = 2;
            GetAnimation().SetLoop(true);
        }
    }

    if (gNumCamSwappers == 0)
    {
        if (EventGet(Event::kEventDeathReset))
        {
            SetDead(true);
        }

        // TODO: states enum
        switch (mState)
        {
            case 1:
                InTheAir();
                break;

            case 2:
            {
                InTheAir();
                const PSX_RECT bRect = VGetBoundingRect();

                const PSX_Point xy = {bRect.x, static_cast<s16>(bRect.y + 5)};
                const PSX_Point wh = {bRect.w, static_cast<s16>(bRect.h + 5)};

                CheckPlatformCollision(xy, wh, *gBaseGameObjects);

                if (mYPos > FP_FromInteger(mMap.GetPath().VGetMapSize().y))
                {
                    SetDead(true);
                }
                break;
            }

            case 3:
                if (FP_Abs(mVelX) < FP_FromInteger(1))
                {
                    GetAnimation().SetLoop(false);
                }

                if (FP_Abs(mVelX) >= FP_FromDouble(0.5))
                {
                    if (mVelX <= FP_FromInteger(0))
                    {
                        mVelX += FP_FromDouble(0.01);
                    }
                    else
                    {
                        mVelX -= FP_FromDouble(0.01);
                    }

                    mPathLine = mPathLine->MoveOnLine(&mXPos, &mYPos, mVelX);
                    if (!mPathLine)
                    {
                        mState = 2;
                        GetAnimation().SetLoop(true);
                    }
                }
                else
                {
                    mVelX = FP_FromInteger(0);
                    mCollectionRect.x = mXPos - ScaleToGridSize(GetSpriteScale()) / FP_FromInteger(2);
                    mCollectionRect.y = mYPos - ScaleToGridSize(GetSpriteScale());
                    mCollectionRect.w = mXPos + ScaleToGridSize(GetSpriteScale()) / FP_FromInteger(2);
                    mCollectionRect.h = mYPos;

                    SetInteractive(true);
                    mState = 4;
                }
                break;

            case 4:
                if (mMap.Is_Point_In_Current_Camera(mCurrentLevel, mCurrentPath, mXPos, mYPos, 0))
                {
                    mDeadTimer = MakeTimer(600);
                }

                if (static_cast<s32>(sGnFrame) > mShimmerTimer)
                {
                    New_TintShiny_Particle(
                        mXPos + GetSpriteScale(),
                        mYPos + (GetSpriteScale() * FP_FromInteger(-7)),
                        FP_FromDouble(0.3),
                        Layer::eLayer_Foreground_36, mResMan, mMap);
                    mShimmerTimer = Math_NextRandom() % 16 + MakeTimer(60);
                }
                if (mDeadTimer < static_cast<s32>(sGnFrame))
                {
                    SetDead(true);
                }
                break;

            case 5:
                mVelY += FP_FromInteger(1);
                mXPos += mVelX;
                mYPos += mVelY;

                if (!mMap.Is_Point_In_Current_Camera(
                        mCurrentLevel,
                        mCurrentPath,
                        mXPos,
                        mVelY + mYPos,
                        0))
                {
                    SetDead(true);
                }
                break;

            default:
                return;
        }
    }
}

bool Meat::OnCollision(BaseAnimatedWithPhysicsGameObject* pHit)
{
    if (!pHit->GetCanExplode())
    {
        return true;
    }

    if (pHit->Type() == ReliveTypes::eMine || pHit->Type() == ReliveTypes::eUXB || pHit->Type() == ReliveTypes::eTimedMine)
    {
        return true;
    }

    const PSX_RECT bRect = pHit->VGetBoundingRect();

    if (mPreviousXPos < FP_FromInteger(bRect.x) || mPreviousXPos > FP_FromInteger(bRect.w))
    {
        mXPos -= mVelX;
        mVelX = (-mVelX / FP_FromInteger(2));
    }
    else
    {
        mYPos -= mVelY;
        mVelY = (-mVelY / FP_FromInteger(2));
    }

    pHit->VOnThrowableHit(this);
    SFX_Play_Pitch(relive::SoundEffects::MeatBounce, 0, -650);
    return false;
}

void Meat::AddToPlatform()
{
    BaseAddToPlatform();
}


s16 Meat::VGetCount()
{
    if (mState == 4 && mBaseThrowableCount == 0)
    {
        return 1;
    }

    return mBaseThrowableCount;
}

void Meat::VOnTrapDoorOpen()
{
    auto pPlatform = static_cast<PlatformBase*>(sObjectIds.Find_Impl(BaseAliveGameObject_PlatformId));
    if (pPlatform)
    {
        pPlatform->VRemove(this);
        BaseAliveGameObject_PlatformId = Guid{};
        if (mState == 3 || mState == 4)
        {
            mState = 1;
        }
    }
}


void Meat::VGetSaveState(SerializedObjectData& buffer)
{
    // Abe owns the unthrown item and recreates it from his aim state.
    if (mState == 0)
        return;

    ThrowableSaveState state(ReliveTypes::eMeat);
    state.mPosition = {mXPos, mYPos};
    state.mPreviousPosition = {mPreviousXPos, mPreviousYPos};
    state.mVelocity = {mVelX, mVelY};
    state.mScale = GetSpriteScale();
    state.mCollisionScale = GetScale();
    state.mRenderLayer = GetAnimation().GetRenderLayer();
    state.mCount = mBaseThrowableCount;
    state.mRemovedFromInventory = mBaseThrowableDead;
    state.mState = static_cast<s16>(mState);
    state.mShimmerTimer = mShimmerTimer;
    state.mLineType = mPathLine ? mPathLine->mLineType : eLineTypes::eNone_m1;
    state.mFrame = GetAnimation().GetCurrentFrame();
    state.mFrameCounter = GetAnimation().GetFrameChangeCounter();
    state.mLoop = GetAnimation().GetLoop();
    state.mRender = GetAnimation().GetRender();
    state.mInteractive = GetInteractive();
    state.mDeadTimer = mDeadTimer;
    state.mPlatformId = PlatformBase::GetRiderPlatformTlvId(*this);
    buffer.Write(state);
}

s16 Meat::RestoreFromSaveState(SerializedObjectData& buffer, ResourceManagerWrapper& resMan, BaseMap& map)
{
    const auto* state = buffer.ReadTmpPtr<ThrowableSaveState>();
    auto* object = relive_new Meat(state->mPosition.x, state->mPosition.y, state->mCount, resMan, map);
    if (!object)
        return 0;

    object->mPreviousXPos = state->mPreviousPosition.x;
    object->mPreviousYPos = state->mPreviousPosition.y;
    object->mVelX = state->mVelocity.x;
    object->mVelY = state->mVelocity.y;
    object->SetSpriteScale(state->mScale);
    object->SetScale(state->mCollisionScale);
    object->GetAnimation().SetRenderLayer(state->mRenderLayer);
    object->mBaseThrowableDead = state->mRemovedFromInventory;
    object->mState = state->mState;
    object->mShimmerTimer = state->mShimmerTimer;
    object->BaseAliveGameObjectCollisionLineType = static_cast<s16>(state->mLineType);
    object->SetRestoredFromQuickSave(true);
    object->mDeadTimer = state->mDeadTimer;
    object->BaseAliveGameObject_PlatformId = state->mPlatformId;
    auto& animation = object->GetAnimation();
    animation.SetCurrentFrame(state->mFrame);
    animation.SetFrameChangeCounter(state->mFrameCounter);
    animation.SetLoop(state->mLoop);
    animation.SetRender(state->mRender);
    object->SetInteractive(state->mInteractive);
    if (state->mInteractive)
    {
        const FP grid = ScaleToGridSize(object->GetSpriteScale());
        object->mCollectionRect = {object->mXPos - grid / FP_FromInteger(2), object->mYPos - grid,
                                   object->mXPos + grid / FP_FromInteger(2), object->mYPos};
    }
    return state->mRemovedFromInventory ? 0 : std::max<s16>(1, state->mCount);
}

} // namespace AO
