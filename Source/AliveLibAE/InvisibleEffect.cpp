#include "stdafx.h"
#include "InvisibleEffect.hpp"
#include "../relive_lib/Function.hpp"
#include "../relive_lib/GameObjects/PossessionFlicker.hpp"
#include "../relive_lib/Clamp.hpp"
#include "../relive_lib/Events.hpp"
#include "../relive_lib/ObjectIds.hpp"
#include "../relive_lib/GameObjects/BaseAliveGameObject.hpp"
#include "stdlib.hpp"
#include "../relive_lib/data_conversion/AnimationConverter.hpp"

#define TRANSITION_FRAMECOUNT 24

InvisibleEffect::InvisibleEffect(BaseAliveGameObject* pTarget, ResourceManagerWrapper& resMan, BaseMap& map)
    : BaseGameObject(true, 0, resMan, map)
{
     SetType(ReliveTypes::eInvisibleEffect);

    mTargetId = pTarget->mBaseGameObjectId;

    mOldPal.mPal = std::make_shared<AnimationPal>(*pTarget->GetAnimation().mAnimRes.mPngPtr->mPal);
    mInvisPal.mPal = std::make_shared<AnimationPal>(*pTarget->GetAnimation().mAnimRes.mPngPtr->mPal);

    mSemiTrans = false;
    mBlending = false;
    if (pTarget->GetAnimation().GetSemiTrans())
    {
        mSemiTrans = true;
    }
    if (pTarget->GetAnimation().GetBlending())
    {
        mBlending = true;
    }

    mOldRenderMode = pTarget->GetAnimation().GetBlendMode();
    mState = InvisibleState::eSetBlendMode1_0;
}

InvisibleEffect::~InvisibleEffect()
{

}

void InvisibleEffect::InstantInvisibility()
{
    auto* target = static_cast<BaseAliveGameObject*>(sObjectIds.Find_Impl(mTargetId));
    if (!target || target->GetDead())
    {
        return;
    }

    ApplyInvisibility(*target);
    DarkenPalette(8 * TRANSITION_FRAMECOUNT);
    target->GetAnimation().LoadPal(mInvisPal);
    mState = InvisibleState::eSetBlendMode1_0;
}

void InvisibleEffect::ApplyInvisibility(BaseAliveGameObject& target)
{
    for (s32 index = 8; index < 256; ++index)
    {
        mInvisPal.mPal->mPal[index].a = 255;
    }

    target.SetInvisible(true);
    auto& animation = target.GetAnimation();
    animation.SetBlending(false);
    animation.SetSemiTrans(true);
    animation.SetBlendMode(relive::TBlendModes::eBlend_1);
}

void InvisibleEffect::DarkenPalette(u8 amount)
{
    for (s32 index = 8; index < 256; ++index)
    {
        auto& color = mInvisPal.mPal->mPal[index];
        color.r = ClampedSub(color.r, amount);
        color.g = ClampedSub(color.g, amount);
        color.b = ClampedSub(color.b, amount);
        if (color.a == 255 && color.r == 0 && color.g == 0 && color.b == 0)
        {
            color.a = 0;
        }
    }
}

void InvisibleEffect::BecomeVisible()
{
    mTransitionFrameCount = 0;
    mState = InvisibleState::eBecomeVisible_4;
}

void InvisibleEffect::ClearInvisibility()
{
    SetUpdateDelay(1);
    mState = InvisibleState::eClearInvisibility_5;
}

void InvisibleEffect::BecomeInvisible()
{
    SetUpdateDelay(1);
    mTransitionFrameCount = 0;
    mState = InvisibleState::eSetInvisibile_1;
}

void InvisibleEffect::VUpdate()
{
    auto pTarget = static_cast<BaseAliveGameObject*>(sObjectIds.Find_Impl(mTargetId));
    if (EventGet(Event::kEventDeathReset))
    {
        SetDead(true);
    }

    if (!pTarget || pTarget->GetDead())
    {
        SetDead(true);
        return;
    }

    switch (mState)
    {
        case InvisibleState::eSetBlendMode1_0:
        {
            pTarget->GetAnimation().SetBlendMode(relive::TBlendModes::eBlend_1);
            return;
        }
        case InvisibleState::eSetInvisibile_1:
        {
            ApplyInvisibility(*pTarget);
            SetUpdateDelay(1);
            mState = InvisibleState::eBecomeInvisible_2;
            return;
        }
        case InvisibleState::eBecomeInvisible_2:
        {
            /* - should never have been possible
            if (pTarget->mAnim.mPalDepth <= 8)
            {
                mState = InvisibleState::eSetBlendMode1_0;
                return;
            }*/

            if (mTransitionFrameCount < TRANSITION_FRAMECOUNT)
            {
                DarkenPalette(8);
                pTarget->GetAnimation().LoadPal(mInvisPal);
                SetUpdateDelay(1);

                mTransitionFrameCount++;
            }
            else
            {
                mTransitionFrameCount = 0;
                mState = InvisibleState::eSetBlendMode1_0;
            }

            break;
        }
        case InvisibleState::eBecomeVisible_4:
        {
            /* TODO - shouldn't be possible
            if (pTarget->mAnim.mPalDepth <= 1)
            {
                mState = InvisibleState::eClearInvisibility_5;
                return;
            }*/

            if (mTransitionFrameCount < TRANSITION_FRAMECOUNT)
            {
                for (s32 idx4 = 1; idx4 < 256; idx4++)
                {
                    if (mOldPal.mPal->mPal[idx4].r ^ mInvisPal.mPal->mPal[idx4].r)
                    {
                        mInvisPal.mPal->mPal[idx4].r = ClampedAdd<u8>(mInvisPal.mPal->mPal[idx4].r, 8,  0, mOldPal.mPal->mPal[idx4].r);
                    }

                    if (mOldPal.mPal->mPal[idx4].g ^ mInvisPal.mPal->mPal[idx4].g)
                    {
                        mInvisPal.mPal->mPal[idx4].g = ClampedAdd<u8>(mInvisPal.mPal->mPal[idx4].g, 8, 0, mOldPal.mPal->mPal[idx4].g);
                    }

                    if (mOldPal.mPal->mPal[idx4].b ^ mInvisPal.mPal->mPal[idx4].b)
                    {
                        mInvisPal.mPal->mPal[idx4].b = ClampedAdd<u8>(mInvisPal.mPal->mPal[idx4].b, 8, 0, mOldPal.mPal->mPal[idx4].b);
                    }
                }

                // TODO
                pTarget->GetAnimation().LoadPal(mInvisPal);

                //Pal_Set(pTarget->mAnim.mPalVramXY, pTarget->mAnim.mPalDepth, (u8*) field_30_pPal2, &field_34_pal_rect2);

                pTarget->GetAnimation().SetBlendMode(relive::TBlendModes::eBlend_1);
                SetUpdateDelay(5);

                mTransitionFrameCount++;
                break;
            }
            else
            {
                mTransitionFrameCount = 0;
                mState = InvisibleState::eClearInvisibility_5;
            }

            break;
        }
        case InvisibleState::eClearInvisibility_5:
        {
            // TODO
             pTarget->GetAnimation().LoadPal(mOldPal);

            //Pal_Set(pTarget->mAnim.mPalVramXY, pTarget->mAnim.mPalDepth, (u8*) field_24_pPal1, &field_28_pal_rect1);

            pTarget->GetAnimation().SetSemiTrans(mSemiTrans);
            pTarget->GetAnimation().SetBlending(mBlending);
            pTarget->GetAnimation().SetBlendMode(mOldRenderMode);

            pTarget->SetInvisible(false);

            SetUpdateDelay(1);
            relive_new PossessionFlicker(pTarget, 16, 255, 128, 128, mResMan, mMap);
            mState = InvisibleState::eSetDead_6;
            break;
        }
        case InvisibleState::eSetDead_6:
        {
            SetDead(true);
            return;
        }
        default:
        {
            return;
        }
    }
}

void InvisibleEffect::VScreenChanged()
{

}
