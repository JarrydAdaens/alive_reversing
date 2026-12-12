#pragma once

#include "../relive_lib/GameObjects/BaseAnimatedWithPhysicsGameObject.hpp"

namespace AO {

class Honey final : public BaseAnimatedWithPhysicsGameObject
{
public:
    Honey(FP xpos, FP ypos, ResourceManagerWrapper& resMan, BaseMap& map);

    virtual void VUpdate() override;
    virtual void VScreenChanged() override;
    void VGetSaveState(SerializedObjectData& buffer) override;
    static void CreateFromSaveState(SerializedObjectData& buffer, ResourceManagerWrapper& resMan, BaseMap& map);

    Guid mTlvInfo;
};

} // namespace AO
