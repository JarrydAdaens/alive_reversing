#pragma once

#include "../GameObjects/BaseAnimatedWithPhysicsGameObject.hpp"

struct ParticleBurst_Item;

enum class BurstType
{
    eRocks,
    eSticks,
    eBigPurpleSparks,
    eBigRedSparks,
    eGreenSparks,
    eSmallPurpleSparks,
    eMeat,
};

class ParticleBurst final : public ::BaseAnimatedWithPhysicsGameObject
{
public:
    ParticleBurst(FP xpos, FP ypos, u32 particleCount, FP scale, BurstType type, ResourceManagerWrapper& resMan, BaseMap& map, s32 fineScale = 13, bool bFadeOut = false);
    ~ParticleBurst();

    virtual void VUpdate() override;
    virtual void VRender(OrderingTable& ot) override;
    void VGetSaveState(SerializedObjectData& save) override;
    static void CreateFromSaveState(SerializedObjectData& save, ResourceManagerWrapper& resMan, BaseMap& map);
    void PreserveImpactOnQuikLoad() { mPreserveImpact = true; }

private:
    ParticleBurst(FP xpos, FP ypos, u32 particleCount, FP scale, BurstType type, ResourceManagerWrapper& resMan,
                  BaseMap& map, s32 fineScale, bool fadeOut, SerializedObjectData* restoredParticles);
    FP Random_Speed(FP scale);

private:
    ParticleBurst_Item* mParticleItems = nullptr;
    s16 mParticleCount = 0;
    u32 mAliveTimer = 0;
    BurstType mType = BurstType::eRocks;
    s16 mFineScale = 0;
    bool mFadeout = false;
    bool mPreserveImpact = false;
};
