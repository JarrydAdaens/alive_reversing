#pragma once

#include "../relive_lib/Collisions.hpp"
#include "../relive_lib/SaveStateBase.hpp"
#include "../relive_lib/Layer.hpp"
#include "../relive_lib/SerializedObjectData.hpp"

namespace AO {

// Rocks and meat share the same loose-item physics and inventory data.
// The prepared item is part of Abe's snapshot.
struct ThrowableSaveState final : SaveStateBase
{
    explicit ThrowableSaveState(ReliveTypes type)
        : SaveStateBase(type, sizeof(*this))
    {
    }

    FP_Point mPosition = {};
    FP_Point mPreviousPosition = {};
    FP_Point mVelocity = {};
    FP mScale = {};
    Scale mCollisionScale = Scale::Fg;
    Layer mRenderLayer = Layer::eLayer_0;
    Guid mPlatformId = {};
    s32 mShimmerTimer = 0;
    s32 mDeadTimer = 0;
    u32 mFrameCounter = 0;
    s32 mFrame = 0;
    s16 mState = 0;
    s16 mCount = 0;
    s16 mRemovedFromInventory = 0;
    s16 mBounceCount = 0;
    eLineTypes mLineType = eLineTypes::eNone_m1;
    bool mLoop = false;
    bool mRender = false;
    bool mInteractive = false;
};

} // namespace AO
