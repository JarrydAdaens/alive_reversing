#include "stdafx.h"
#include "PlatformBase.hpp"
#include "../MapWrapper.hpp"
#include "../Collisions.hpp"
#include "../AliveLibAE/stdlib.hpp"
#include "../FixedPoint.hpp"
#include "../data_conversion/relive_tlvs.hpp"
#include "../GameType.hpp"
#include "FatalError.hpp"
#include "BaseMap.hpp"
#include "ObjectIds.hpp"

DynamicArrayT<BaseGameObject>* PlatformBase::sPlatformsArray = nullptr;

void PlatformBase::MakeArray()
{
    FreeArray();
    sPlatformsArray = relive_new DynamicArrayT<BaseGameObject>(20); // For trap doors/dynamic platforms
}

void PlatformBase::FreeArray()
{
    relive_delete sPlatformsArray;
    sPlatformsArray = nullptr;
}

DynamicArrayT<BaseGameObject>& PlatformBase::Platforms()
{
    if (!sPlatformsArray)
    {
        ALIVE_FATAL("sPlatformsArray is null");
    }
    return *sPlatformsArray;
}

Guid PlatformBase::GetRiderPlatformTlvId(const BaseAliveGameObject& rider)
{
    const auto* platform = sObjectIds.Find_Impl(rider.BaseAliveGameObject_PlatformId);
    return platform ? platform->mBaseGameObjectTlvInfo : Guid{};
}

void PlatformBase::RestoreRiderPlatform(BaseAliveGameObject& rider, bool recoverFromPosition)
{
    const Guid platformTlvId = rider.BaseAliveGameObject_PlatformId;
    rider.BaseAliveGameObject_PlatformId = Guid{};
    const bool hasPlatformId = platformTlvId.IsValid();
    const auto lineType = static_cast<eLineTypes>(rider.BaseAliveGameObjectCollisionLineType);
    const bool hasDynamicFloor = lineType == eLineTypes::eDynamicCollision_32 || lineType == eLineTypes::eBackgroundDynamicCollision_36;
    if (!hasPlatformId && !(recoverFromPosition && hasDynamicFloor))
    {
        return;
    }

    auto& platforms = Platforms();
    for (s32 index = 0; index < platforms.Size(); ++index)
    {
        auto* platform = static_cast<PlatformBase*>(platforms.ItemAt(index));
        if (!platform || platform->GetDead() || platform->mCurrentLevel != rider.mCurrentLevel
            || platform->mCurrentPath != rider.mCurrentPath || !platform->mPlatformBaseCollisionLine)
        {
            continue;
        }

        auto* line = platform->mPlatformBaseCollisionLine;
        const auto& rect = line->mRect;
        const bool matches = hasPlatformId
            ? platform->mBaseGameObjectTlvInfo == platformTlvId
            : line->mLineType == lineType && FP_GetExponent(rider.mYPos) == rect.y
                && rider.mXPos >= FP_FromInteger(rect.x) && rider.mXPos <= FP_FromInteger(rect.w);
        if (matches)
        {
            platform->VAdd(&rider);
            rider.BaseAliveGameObject_PlatformId = platform->mBaseGameObjectId;
            rider.BaseAliveGameObjectCollisionLine = line;
            rider.BaseAliveGameObjectCollisionLineType = -1;
            return;
        }
    }
}

PlatformBase::PlatformBase(ResourceManagerWrapper& resMan, BaseMap& map)
    : BaseAliveGameObject(0, resMan, map)
{
}

void PlatformBase::VAdd(BaseAliveGameObject* /*pObj*/)
{
    mPlatformBaseCount++;

    if (mPlatformBaseCollisionLine)
    {
        SyncCollisionLinePosition();
    }
}

void PlatformBase::VRemove(BaseAliveGameObject* /*pObj*/)
{
    mPlatformBaseCount--;
}

void PlatformBase::AddDynamicCollision(AnimId animId, relive::Path_TLV* pTlv, const Guid& tlvId)
{
    mXPos = FP_FromInteger(pTlv->mTopLeftX);
    mYPos = FP_FromInteger(pTlv->mTopLeftY);

    mPlatformBaseTlvInfo = tlvId;

    mVelX = FP_FromInteger(0);
    mVelY = FP_FromInteger(0);

    if (GetGameType() == GameType::eAo)
    {
        mYOffset = 0;
    }

    mPlatformBaseCount = 0;

    Animation_Init(GetAnimRes(animId));

    if (GetSpriteScale() == FP_FromInteger(1))
    {
        GetAnimation().SetRenderLayer(Layer::eLayer_BeforeShadow_25);
        SetScale(Scale::Fg);
    }
    else
    {
        GetAnimation().SetRenderLayer(Layer::eLayer_BeforeShadow_Half_6);
        SetScale(Scale::Bg);
    }

    const PerFrameInfo* pFrameHeader = GetAnimation().Get_FrameHeader(0);
    // TODO: Check field_8_data.points[1].y
    mYPos += FP_NoFractional(FP_FromInteger(-pFrameHeader->mBoundMin.y) * GetSpriteScale());
    mXPos = FP_FromInteger((pTlv->mTopLeftX + pTlv->mBottomRightX) / 2);

    mPlatformBaseCollisionLine = gCollisions->Add_Dynamic_Collision_Line(
        pTlv->mTopLeftX,
        pTlv->mTopLeftY,
        pTlv->mBottomRightX,
        pTlv->mTopLeftY,
        eLineTypes::eDynamicCollision_32);

    mPlatformBaseXOffset = FP_GetExponent(FP_FromInteger(pTlv->mTopLeftX) - mXPos);
    mPlatformBaseWidthOffset = FP_GetExponent(FP_FromInteger(pTlv->mBottomRightX) - mXPos);
    mPlatformBaseYOffset = FP_GetExponent(FP_FromInteger(pTlv->mTopLeftY) - mYPos);
    mPlatformBaseHeightOffset = FP_GetExponent(FP_FromInteger(pTlv->mTopLeftY) - mYPos);

    PlatformBase::Platforms().Push_Back(this);
}

PlatformBase::~PlatformBase()
{
    PlatformBase::Platforms().Remove_Item(this);

    if (mPlatformBaseCollisionLine)
    {
        if (mMap.mCurrentLevel == mCurrentLevel && mMap.mCurrentPath == mCurrentPath)
        {
            Rect_Clear(&mPlatformBaseCollisionLine->mRect);
        }
    }
}

void PlatformBase::SyncCollisionLinePosition()
{
    mPlatformBaseCollisionLine->mRect.x = FP_GetExponent(mXPos + FP_FromInteger(mPlatformBaseXOffset));
    mPlatformBaseCollisionLine->mRect.w = FP_GetExponent(mXPos + FP_FromInteger(mPlatformBaseWidthOffset));
    mPlatformBaseCollisionLine->mRect.y = FP_GetExponent(mYPos + FP_FromInteger(mPlatformBaseYOffset));
    mPlatformBaseCollisionLine->mRect.h = FP_GetExponent(mYPos + FP_FromInteger(mPlatformBaseHeightOffset));
}
