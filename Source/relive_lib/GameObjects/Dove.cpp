#include "stdafx.h"
#include "Dove.hpp"
#include "../SaveStateBase.hpp"
#include "../SerializedObjectData.hpp"
#include "../Sound/Midi.hpp"
#include "Math.hpp"
#include "../Events.hpp"
#include "Sfx.hpp"
#include "../Grid.hpp"
#include "../MapWrapper.hpp"
#include "../FixedPoint.hpp"
#include "../../AliveLibAO/Midi.hpp"
#include "../../AliveLibAO/Math.hpp"
#include "../GameType.hpp"
#include "ScreenManager.hpp"
#include "BaseAliveGameObject.hpp"
#include "BaseMap.hpp"

static bool bTheOneControllingTheMusic = false;
static DynamicArrayT<Dove> gDovesArray{10};
static s32 sAbePortalTimer = 0;
static s16 sAbePortalWidth = 0;
static s16 sAbePortalDirection = 0;

void Dove::LoadAnimations()
{
    mLoadedAnims.push_back(mResMan.LoadAnimation(AnimId::Dove_Flying));
    mLoadedAnims.push_back(mResMan.LoadAnimation(AnimId::Dove_Idle));
}

static inline void PlayAmbientSeq()
{
    if (GetGameType() == GameType::eAo)
    {
        SND_SEQ_PlaySeq(AO::SeqId::Unknown_24, 0, 1);
    }
    else
    {
        SND_SEQ_PlaySeq(::SeqId::NecrumAmbient2_17, 0, 1);
    }
}

static inline void StopAmbientSeq()
{
    if (GetGameType() == GameType::eAo)
    {
        SND_SEQ_Stop(AO::SeqId::Unknown_24);
    }
    else
    {
        SND_SEQ_Stop(SeqId::NecrumAmbient2_17);
    }
}

Dove::Dove(AnimId animId, const Guid& tlvId, FP scale, ResourceManagerWrapper& resMan, BaseMap& map)
    : BaseAnimatedWithPhysicsGameObject(0, resMan, map),
    mDoveState(State::eOnGround_0),
    mKeepInGlobalArray(false),
    mFlyingAnimation(animId == AnimId::Dove_Flying),
    mTlvInfo(tlvId)
{
    SetType(ReliveTypes::eDove);

    mBaseGameObjectTlvInfo = tlvId;
    LoadAnimations();
    Animation_Init(GetAnimRes(animId));

    GetAnimation().SetSemiTrans(false);

    gDovesArray.Push_Back(this);

    GetAnimation().SetSpriteScale(scale);
    SetSpriteScale(scale);
    if (scale == FP_FromInteger(1))
    {
        SetScale(Scale::Fg);
        GetAnimation().SetRenderLayer(Layer::eLayer_27);
    }
    else
    {
        SetScale(Scale::Bg);
        GetAnimation().SetRenderLayer(Layer::eLayer_8);
    }

    mVelX = FP_FromInteger(Math_NextRandom() / 12 - 11);
    GetAnimation().SetFlipX(mVelX < FP_FromInteger(0));

    mFlightSeed = Math_NextRandom();
    mVelY = FP_FromInteger(-4 - (mFlightSeed % 4));
    GetAnimation().SetFrame(Math_NextRandom() % 8);

    if (mMap.mCurrentLevel == EReliveLevelIds::eStockYards || mMap.mCurrentLevel == EReliveLevelIds::eStockYardsReturn)
    {
        mRGB.SetRGB(30, 30, 30);
    }

    if (bTheOneControllingTheMusic)
    {
        return;
    }

    PlayAmbientSeq();
    bTheOneControllingTheMusic = true;
}

Dove::Dove(AnimId animId, FP xpos, FP ypos, FP scale, ResourceManagerWrapper& resMan, BaseMap& map)
    : BaseAnimatedWithPhysicsGameObject(0, resMan, map),
    mDoveState(State::eFlyAway_1),
    mKeepInGlobalArray(true),
    mFlyingAnimation(animId == AnimId::Dove_Flying),
    mTlvInfo({})
{
    SetType(ReliveTypes::eDove);

    mBaseGameObjectTlvInfo = mBaseGameObjectId;
    mLoadedAnims.push_back(mResMan.LoadAnimation(animId));
    Animation_Init(GetAnimRes(animId));

    GetAnimation().SetSemiTrans(false);
    GetAnimation().SetSpriteScale(scale);
    SetSpriteScale(scale);

    if (scale == FP_FromInteger(1))
    {
        GetAnimation().SetRenderLayer(Layer::eLayer_27);
    }
    else
    {
        GetAnimation().SetRenderLayer(Layer::eLayer_8);
    }

    mVelX = FP_FromInteger(Math_NextRandom() / 12 - 11);
    GetAnimation().SetFlipX(mVelX < FP_FromInteger(0));

    mFlightSeed = Math_NextRandom();
    mVelY = FP_FromInteger(-4 - (mFlightSeed % 4));

    mXPos = xpos;
    mYPos = ypos;

    // TODO: factor out
    s32 rndVal = GetGameType() == GameType::eAo ? 8 : 7;

    GetAnimation().SetFrame(Math_NextRandom() % rndVal);

    if (mMap.mCurrentLevel == EReliveLevelIds::eStockYards || mMap.mCurrentLevel == EReliveLevelIds::eStockYardsReturn)
    {
        mRGB.SetRGB(30, 30, 30);
    }

    if (bTheOneControllingTheMusic)
    {
        return;
    }
    PlayAmbientSeq();
    bTheOneControllingTheMusic = true;
}

Dove::~Dove()
{
    if (!mKeepInGlobalArray)
    {
        gDovesArray.Remove_Item(this);
        if (mTlvInfo.IsValid())
        {
            mMap.TLV_Reset(mTlvInfo);
        }
    }

    if (bTheOneControllingTheMusic)
    {
        StopAmbientSeq();
        bTheOneControllingTheMusic = false;
    }
}

void Dove::AsAlmostACircle(FP xpos, FP ypos, u8 angle)
{
    AsACircle(xpos, ypos, angle);
    mDoveState = State::eAlmostACircle_4;
}

void Dove::AsACircle(FP xpos, FP ypos, u8 angle)
{
    mJoinX = xpos;
    mJoinY = ypos;
    mAngle = angle;
    mDoveState = State::eCircle_3;
}

void Dove::AsJoin(FP xpos, FP ypos)
{
    mJoinX = xpos;
    mJoinY = ypos;
    mDoveState = State::eJoin_2;
    mJoinDeadTimer = MakeTimer(47);
}

u8 Dove::NextFlightRandom()
{
    return GetGameType() == GameType::eAo ? AO::gRandomBytes[mFlightSeed++] : Math_NextRandom();
}

void Dove::FlyAway(bool spookedInstantly)
{
    if (mDoveState != State::eFlyAway_1)
    {
        mDoveState = State::eFlyAway_1;
        if (spookedInstantly)
        {
            mFlyAwayCounter = -1;
        }
        else
        {
            // extra delay before flying away
            mFlyAwayCounter = -10 - NextFlightRandom() % 10;
        }
    }
}

static bool sExtraSeqStarted = false;

void Dove::VUpdate()
{
    if (EventGet(Event::kEventDeathReset))
    {
        SetDead(true);
    }

    if (!bTheOneControllingTheMusic)
    {
        PlayAmbientSeq();
        bTheOneControllingTheMusic = true;
    }

    switch (mDoveState)
    {
        case State::eOnGround_0:
            if (EventGet(Event::kEventSpeaking))
            {
                Dove::All_FlyAway(false); // something is speaking, leg it
            }

            if (EventGet(Event::kEventNoise))
            {
                if (GetGameType() == GameType::eAo)
                {
                    if (FP_GetExponent(FP_Abs(mXPos - sControlledCharacter->mXPos)) < 100)
                    {
                        Dove::All_FlyAway(false);
                    }
                }
                else
                {
                    // player getting near
                    if (VIsObjNearby(ScaleToGridSize(GetSpriteScale()) * FP_FromInteger(2), sControlledCharacter))
                    {
                        Dove::All_FlyAway(true);
                    }
                    if (VIsObjNearby(ScaleToGridSize(GetSpriteScale()) * FP_FromInteger(4), sControlledCharacter))
                    {
                        // noise is too near, leg it
                        Dove::All_FlyAway(false);
                    }
                }
            }
            break;

        case State::eFlyAway_1:
            mFlyAwayCounter++;
            if (mFlyAwayCounter == 0)
            {
                GetAnimation().Set_Animation_Data(GetAnimRes(AnimId::Dove_Flying));
                mFlyingAnimation = true;
                if (!sExtraSeqStarted)
                {
                    sExtraSeqStarted = true;
                    SfxPlayMono(relive::SoundEffects::Dove, 0);
                }
            }

            if (mFlyAwayCounter > 0)
            {
                mXPos += mVelX;
                mYPos += mVelY;
            }

            mVelY = (mVelY * FP_FromDouble(1.03));
            mVelX = (mVelX * FP_FromDouble(1.03));

            if (mFlyAwayCounter >= (25 - (NextFlightRandom() % 8)))
            {
                mFlyAwayCounter += (NextFlightRandom() % 8) - 25;
                mVelX = -mVelX;
            }

            GetAnimation().SetFlipX(mVelX < FP_FromInteger(0));
            break;

        case State::eJoin_2:
        {
            if (static_cast<s32>(sGnFrame) > mJoinDeadTimer)
            {
                SetDead(true);
            }

            const FP xOff = GetAnimation().GetFlipX() ? FP_FromInteger(4) : FP_FromInteger(-4);
            mVelX = (xOff + mJoinX - mXPos) / FP_FromInteger(8);
            mVelY = (mJoinY - mYPos) / FP_FromInteger(8);
            mXPos += mVelX;
            mYPos += mVelY;
        }
            return;

        case State::eCircle_3:
            mAngle += 4;

            // Spin around this point
            mXPos = ((Math_Sine(mAngle) * FP_FromInteger(30)) * GetSpriteScale()) + mJoinX;
            mYPos = ((Math_Cosine(mAngle) * FP_FromInteger(35)) * GetSpriteScale()) + mJoinY;
            return;

        case State::eAlmostACircle_4:
            if (sAbePortalTimer != static_cast<s32>(sGnFrame))
            {
                // increase or decrease the width of the Abe portal
                sAbePortalTimer = sGnFrame;
                sAbePortalWidth += sAbePortalDirection;

                if (sAbePortalWidth == 0)
                {
                    // expanding
                    sAbePortalDirection = 1;
                }
                else if (sAbePortalWidth == 30)
                {
                    // contracting
                    sAbePortalDirection = -1;
                }
            }
            mAngle += 4;
            mXPos = ((Math_Sine(mAngle) * FP_FromInteger(sAbePortalWidth)) * GetSpriteScale()) + mJoinX;
            mYPos = ((Math_Cosine(mAngle) * FP_FromInteger(35)) * GetSpriteScale()) + mJoinY;
            return;

        default:
            break;
    }

    if (GetGameType() == GameType::eAo)
    {
        const s32 doveScreenYPos = FP_GetExponent(FP_Abs(mYPos - gScreenManager->mCamPos->y));
        if (doveScreenYPos > gScreenManager->mCamYOff)
        {
            SetDead(true);
        }

        const s32 doveScreenXPos = FP_GetExponent(FP_Abs(mXPos - gScreenManager->mCamPos->x));
        if (doveScreenXPos > gScreenManager->mCamXOff)
        {
            SetDead(true);
        }
    }
    else
    {
        if (!mMap.Is_Point_In_Current_Camera(
                mCurrentLevel,
                mCurrentPath,
                mXPos,
                mYPos,
                0))
        {
            SetDead(true);
        }
    }
}

void Dove::All_FlyAway(bool spookedInstantly)
{
    for (s32 i = 0; i < gDovesArray.Size(); i++)
    {
        Dove* pDove = gDovesArray.ItemAt(i);
        if (!pDove)
        {
            break;
        }

        pDove->FlyAway(spookedInstantly);
    }

    sExtraSeqStarted = false;
    if (bTheOneControllingTheMusic)
    {
        StopAmbientSeq();
        bTheOneControllingTheMusic = false;
    }
}

namespace {
struct DoveSaveState final : SaveStateBase
{
    DoveSaveState() : SaveStateBase(ReliveTypes::eDove, sizeof(*this)) {}
    Guid mPlacement = {};
    Guid mSnapshotId = {};
    FP_Point mPosition = {};
    FP_Point mVelocity = {};
    FP_Point mJoin = {};
    FP mScale = {};
    s32 mJoinDeadTimer = 0;
    s32 mFrame = 0;
    u32 mFrameCounter = 0;
    s32 mPortalTimer = 0;
    s16 mPortalWidth = 0;
    s16 mPortalDirection = 0;
    s16 mFlyAwayCounter = 0;
    s16 mState = 0;
    s8 mAngle = 0;
    u8 mFlightSeed = 0;
    bool mFlyingAnimation = false;
    bool mFlip = false;
};
}

void Dove::VGetSaveState(SerializedObjectData& buffer)
{
    // Portal activation already restores at the open stage. Doves still
    // joining that portal are gone by then.
    if (GetGameType() != GameType::eAo || mDoveState == State::eJoin_2)
        return;

    DoveSaveState state;
    state.mPlacement = mTlvInfo;
    state.mSnapshotId = mBaseGameObjectTlvInfo;
    state.mPosition = {mXPos, mYPos};
    state.mVelocity = {mVelX, mVelY};
    state.mJoin = {mJoinX, mJoinY};
    state.mScale = GetSpriteScale();
    state.mJoinDeadTimer = mJoinDeadTimer;
    state.mFrame = GetAnimation().GetCurrentFrame();
    state.mFrameCounter = GetAnimation().GetFrameChangeCounter();
    state.mPortalTimer = sAbePortalTimer;
    state.mPortalWidth = sAbePortalWidth;
    state.mPortalDirection = sAbePortalDirection;
    state.mFlyAwayCounter = mFlyAwayCounter;
    state.mState = static_cast<s16>(mDoveState);
    state.mAngle = mAngle;
    state.mFlightSeed = mFlightSeed;
    state.mFlyingAnimation = mFlyingAnimation;
    state.mFlip = GetAnimation().GetFlipX();
    buffer.Write(state);
}

void Dove::CreateFromSaveState(SerializedObjectData& buffer, ResourceManagerWrapper& resMan, BaseMap& map)
{
    const auto* state = buffer.ReadTmpPtr<DoveSaveState>();
    const auto anim = state->mFlyingAnimation ? AnimId::Dove_Flying : AnimId::Dove_Idle;
    auto* dove = state->mPlacement.IsValid()
        ? relive_new Dove(anim, state->mPlacement, state->mScale, resMan, map)
        : relive_new Dove(anim, state->mPosition.x, state->mPosition.y, state->mScale, resMan, map);
    if (!dove)
        return;
    dove->mBaseGameObjectTlvInfo = state->mSnapshotId;
    dove->mXPos = state->mPosition.x;
    dove->mYPos = state->mPosition.y;
    dove->mVelX = state->mVelocity.x;
    dove->mVelY = state->mVelocity.y;
    dove->mJoinX = state->mJoin.x;
    dove->mJoinY = state->mJoin.y;
    dove->mJoinDeadTimer = state->mJoinDeadTimer;
    dove->mFlyAwayCounter = state->mFlyAwayCounter;
    dove->mDoveState = static_cast<State>(state->mState);
    dove->mAngle = state->mAngle;
    dove->mFlightSeed = state->mFlightSeed;
    dove->GetAnimation().SetCurrentFrame(state->mFrame);
    dove->GetAnimation().SetFrameChangeCounter(state->mFrameCounter);
    dove->GetAnimation().SetFlipX(state->mFlip);
    sAbePortalTimer = state->mPortalTimer;
    sAbePortalWidth = state->mPortalWidth;
    sAbePortalDirection = state->mPortalDirection;
}
