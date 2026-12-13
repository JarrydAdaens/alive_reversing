#include "stdafx_ao.h"
#include "Rock.hpp"
#include "Bat.hpp"
#include "ThrowableSaveState.hpp"
#include "../AliveLibAE/stdlib.hpp"
#include "../relive_lib/GameObjects/Grenade.hpp"
#include "../relive_lib/GameObjects/ThrowableArray.hpp"
#include "Math.hpp"
#include "../relive_lib/Events.hpp"
#include "Sfx.hpp"
#include "../relive_lib/Collisions.hpp"
#include "Engine.hpp"
#include "../relive_lib/GameObjects/Particle.hpp"
#include "../relive_lib/Grid.hpp"
#include "Map.hpp"
#include "../relive_lib/FixedPoint.hpp"

namespace AO {

Rock::Rock(FP xpos, FP ypos, s16 count, ResourceManagerWrapper& resMan, BaseMap& map)
    : BaseThrowable(resMan, map)
{
    SetType(ReliveTypes::eRock);

    mBaseThrowableDead = 0;

    mLoadedAnims.push_back(resMan.LoadAnimation(AnimId::Rock));
    Animation_Init(GetAnimRes(AnimId::Rock));

    SetInteractive(false);
    GetAnimation().SetRender(false);
    GetAnimation().SetSemiTrans(false);

    mXPos = xpos;
    mYPos = ypos;

    mPreviousXPos = xpos;
    mPreviousYPos = ypos;

    mVelX = FP_FromInteger(0);
    mVelY = FP_FromInteger(0);

    mBaseThrowableCount = count;
    mState = RockStates::eNone_0;

    mLoadedPals.push_back(resMan.LoadPal(PalId::BlueRock));

    if (mMap.mCurrentLevel == EReliveLevelIds::eStockYards || mMap.mCurrentLevel == EReliveLevelIds::eStockYardsReturn)
    {
        // TODO: I think this only existed in certain lvls, will need a way to know
        // which pal to use per lvl/path
        GetAnimation().LoadPal(GetPalRes(PalId::BlueRock));
    }
    else
    {
        GetAnimation().ReloadPal();
    }

    mBounceCount = 0;

    CreateShadow();
}

Rock::~Rock()
{
    if (!gInfiniteThrowables && !mBaseThrowableDead)
    {
        if (gThrowableArray)
        {
            gThrowableArray->Remove(mBaseThrowableCount >= 1 ? mBaseThrowableCount : 1);
        }
    }
}

void Rock::VUpdate()
{
    if (GetRestoredFromQuickSave())
    {
        SetRestoredFromQuickSave(false);
        if (BaseAliveGameObjectCollisionLineType != -1)
        {
            FP hitX = {}, hitY = {};
            gCollisions->Raycast(mXPos, mYPos - FP_FromInteger(2), mXPos, mYPos + FP_FromInteger(2),
                                 &mPathLine, &hitX, &hitY,
                                 CollisionMask(static_cast<eLineTypes>(BaseAliveGameObjectCollisionLineType)));
            BaseAliveGameObjectCollisionLineType = -1;
        }
        if (!mPathLine && mState == RockStates::eRolling_2)
        {
            mState = RockStates::eBouncing_4;
            GetAnimation().SetLoop(true);
        }
    }

    if (EventGet(Event::kEventDeathReset))
    {
        SetDead(true);
    }

    switch (mState)
    {
        case RockStates::eFallingOutOfRockSack_1:
            InTheAir();
            return;

        case RockStates::eRolling_2:
            if (FP_Abs(mVelX) >= FP_FromInteger(1))
            {
                if (mVelX < FP_FromInteger(0))
                {
                    mVelX += FP_FromDouble(0.01);
                }
                else
                {
                    mVelX -= FP_FromDouble(0.01);
                }

                mPathLine->MoveOnLine(
                    &mXPos,
                    &mYPos,
                    mVelX);

                if (!mPathLine)
                {
                    mState = RockStates::eBouncing_4;
                    GetAnimation().SetLoop(true);
                }
            }
            else
            {
                const s16 x_exp = FP_GetExponent(mXPos);
                const s32 xSnapped = (x_exp & 0xFC00) + SnapToXGrid_AO(GetSpriteScale(), x_exp & 0x3FF);
                if (abs(xSnapped - x_exp) > 1)
                {
                    mPathLine = mPathLine->MoveOnLine(
                        &mXPos,
                        &mYPos,
                        mVelX);
                    if (!mPathLine)
                    {
                        mState = RockStates::eBouncing_4;
                        GetAnimation().SetLoop(true);
                    }
                }
                else
                {
                    mVelX = FP_FromInteger(0);
                    mCollectionRect.x = mXPos - (ScaleToGridSize(GetSpriteScale()) / FP_FromInteger(2));
                    mCollectionRect.w = mXPos + (ScaleToGridSize(GetSpriteScale()) / FP_FromInteger(2));

                    SetInteractive(true);

                    GetAnimation().SetLoop(false);
                    mCollectionRect.y = mYPos - ScaleToGridSize(GetSpriteScale());
                    mCollectionRect.h = mYPos;
                    mState = RockStates::eOnGround_3;
                    mShimmerTimer = sGnFrame;
                }
            }
            return;

        case RockStates::eOnGround_3:
            if (static_cast<s32>(sGnFrame) > mShimmerTimer)
            {
                New_TintShiny_Particle(
                    (GetSpriteScale() * FP_FromInteger(1)) + mXPos,
                    (GetSpriteScale() * FP_FromInteger(-7)) + mYPos,
                    FP_FromDouble(0.3),
                    Layer::eLayer_Foreground_36, mResMan, mMap);
                mShimmerTimer = (Math_NextRandom() % 16) + MakeTimer(60);
            }
            return;

        case RockStates::eBouncing_4:
        {
            InTheAir();
            const PSX_RECT bRect = VGetBoundingRect();
            const PSX_Point xy = {bRect.x, static_cast<s16>(bRect.y + 5)};
            const PSX_Point wh = {bRect.w, static_cast<s16>(bRect.h + 5)};
            CheckPlatformCollision(xy, wh, *gBaseGameObjects);

            if (mVelY > FP_FromInteger(30))
            {
                mState = RockStates::eFallingOutOfWorld_5;
            }
        }
            return;

        case RockStates::eFallingOutOfWorld_5:
            mVelY += FP_FromInteger(1);
            mXPos += mVelX;
            mYPos += mVelY;
            if (!mMap.Is_Point_In_Current_Camera(
                    mCurrentLevel,
                    mCurrentPath,
                    mXPos,
                    mYPos,
                    0))
            {
                SetDead(true);
            }
            return;
        default:
            return;
    }
}

//TODO Identical to AE - merge
void Rock::VScreenChanged()
{
    if (mMap.PathChanged()
        || mMap.LevelChanged())
    {
        SetDead(true);
    }
}

bool Rock::VIsFalling()
{
    // Same as meat falling func - compiler seems to have made them both
    // use the same func, or should it go in the base ??
    return mState == RockStates::eFallingOutOfWorld_5;
}

bool Rock::VCanThrow()
{
    return mState == RockStates::eBouncing_4;
}

//TODO Identical to AE - merge
void Rock::VThrow(FP velX, FP velY)
{
    mVelX = velX;
    mVelY = velY;

    GetAnimation().SetRender(true);

    if (mBaseThrowableCount == 0)
    {
        mState = RockStates::eBouncing_4;
    }
    else
    {
        mState = RockStates::eFallingOutOfRockSack_1;
    }
}

void Rock::InTheAir()
{
    mPreviousXPos = mXPos;
    mPreviousYPos = mYPos;

    if (mVelY > FP_FromInteger(30))
    {
        SetDead(true);
    }

    mVelY += FP_FromInteger(1);

    mXPos += mVelX;
    mYPos += mVelY;

    u16 result = 0;
    mXPos = CamX_VoidSkipper(mXPos, mVelX, 8, &result);
    mYPos = CamY_VoidSkipper(mYPos, mVelY, 8, &result);

    FP hitX = {};
    FP hitY = {};
    if (gCollisions->Raycast(
            mPreviousXPos,
            mPreviousYPos,
            mXPos,
            mYPos,
            &mPathLine,
            &hitX,
            &hitY,
            GetSpriteScale() == FP_FromInteger(1) ? kFgWallsOrFloor : kBgWallsOrFloor))
    {
        switch (mPathLine->mLineType)
        {
            case eLineTypes::eFloor_0:
            case eLineTypes::eBackgroundFloor_4:
            case eLineTypes::eDynamicCollision_32:
            case eLineTypes::eBackgroundDynamicCollision_36:
                if (mVelY > FP_FromInteger(0))
                {
                    if (mState != RockStates::eBouncing_4 || mVelY >= FP_FromInteger(5))
                    {
                        if (mState != RockStates::eFallingOutOfRockSack_1 || mVelY >= FP_FromInteger(1))
                        {
                            mYPos = hitY;
                            mVelY = (-mVelY / FP_FromInteger(2));
                            mVelX = (mVelX / FP_FromInteger(2));
                            s32 vol = 20 * (4 - mBounceCount);
                            if (vol < 40)
                            {
                                vol = 40;
                            }
                            SfxPlayMono(relive::SoundEffects::RockBounce, vol);
                            EventBroadcast(Event::kEventNoise, this);
                            EventBroadcast(Event::kEventSuspiciousNoise, this);
                            mBounceCount++;
                        }
                        else
                        {
                            mState = RockStates::eRolling_2;
                            if (mVelX >= FP_FromInteger(0) && mVelX < FP_FromInteger(1))
                            {
                                mVelX = FP_FromInteger(1);
                            }

                            if (mVelX < FP_FromInteger(0) && mVelX > FP_FromInteger(-1))
                            {
                                mVelX = FP_FromInteger(-1);
                            }
                        }
                    }
                    else
                    {
                        mState = RockStates::eFallingOutOfWorld_5;
                    }
                }
                break;

            case eLineTypes::eWallLeft_1:
            case eLineTypes::eBackgroundWallLeft_5:
                if (mVelX < FP_FromInteger(0))
                {
                    BounceHorizontally( hitX, hitY );
                }
                break;
            case eLineTypes::eWallRight_2:
            case eLineTypes::eBackgroundWallRight_6:
                if (mVelX > FP_FromInteger(0))
                {
                    BounceHorizontally( hitX, hitY );
                }
                break;

            default:
                return;
        }
    }
}

//TODO Identical to AE - merge
void Rock::BounceHorizontally( FP hitX, FP hitY )
{
    mVelX = (-mVelX / FP_FromInteger(2));
    mXPos = hitX;
    mYPos = hitY;
    s32 vol = 20 * (4 - mBounceCount);
    if (vol < 40)
    {
        vol = 40;
    }

    SfxPlayMono(relive::SoundEffects::RockBounce, vol);
    EventBroadcast(Event::kEventNoise, this);
    EventBroadcast(Event::kEventSuspiciousNoise, this);
}

//TODO Identical to AE - merge
bool Rock::OnCollision(BaseAnimatedWithPhysicsGameObject* pObj)
{
    if (!pObj->GetCanExplode() && !Bat::CanBounceThrowable(*pObj, GetSpriteScale()))
    {
        return true;
    }

    const PSX_RECT bRect = pObj->VGetBoundingRect();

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

    pObj->VOnThrowableHit(this);

    SfxPlayMono(relive::SoundEffects::RockBounceOnMine, 80);
    return false;
}



void Rock::VTimeToExplodeRandom()
{
    // Empty ?
}


void Rock::VGetSaveState(SerializedObjectData& buffer)
{
    // Abe owns the unthrown item and recreates it from his aim state.
    if (mState == RockStates::eNone_0)
        return;

    ThrowableSaveState state(ReliveTypes::eRock);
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
    state.mBounceCount = mBounceCount;
    buffer.Write(state);
}

s16 Rock::RestoreFromSaveState(SerializedObjectData& buffer, ResourceManagerWrapper& resMan, BaseMap& map)
{
    const auto* state = buffer.ReadTmpPtr<ThrowableSaveState>();
    auto* object = relive_new Rock(state->mPosition.x, state->mPosition.y, state->mCount, resMan, map);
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
    object->mState = static_cast<RockStates>(state->mState);
    object->mShimmerTimer = state->mShimmerTimer;
    object->BaseAliveGameObjectCollisionLineType = static_cast<s16>(state->mLineType);
    object->SetRestoredFromQuickSave(true);
    object->mBounceCount = state->mBounceCount;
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
