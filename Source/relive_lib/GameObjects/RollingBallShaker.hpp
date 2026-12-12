#pragma once

#include "BaseGameObject.hpp"
#include "../Primitives.hpp"

class RollingBallShaker final : public ::BaseGameObject
{
public:
    RollingBallShaker(ResourceManagerWrapper& resMan, BaseMap& map);
    ~RollingBallShaker();

    virtual void VUpdate() override;
    void VGetSaveState(SerializedObjectData& buffer) override;
    static void CreateFromSaveState(SerializedObjectData& buffer, ResourceManagerWrapper& resMan, BaseMap& map);
    virtual void VRender(OrderingTable& ot) override;

    Prim_ScreenOffset mPrimScreenOffset = {};
    s16 mShakeTableIdx = 0;
    bool mStopShaking = false;
};
