#pragma once

#include "SacredStoneArt.hpp"
#include "../relive_lib/FixedPoint.hpp"
#include "../relive_lib/Psx.hpp"
#include "../relive_lib/data_conversion/guid.hpp"
#include <set>
#include <vector>

class BaseMap;
class BinaryPath;

namespace AO {

enum class SacredStoneState
{
    Dormant,
    Active,
    Used,
};

struct SacredStoneCheckpointHistory final
{
    Guid mActive;
    std::set<Guid> mUsed;

    void Activate(const Guid& id);
    SacredStoneState State(const Guid& id) const;
};

struct SacredStonePlacement final
{
    Guid mId;
    SacredStoneVariant mVariant = SacredStoneVariant::Core;
    s32 mGroundX = 0;
    s32 mGroundY = 0;
    bool mFullScale = true;
    PSX_RECT mFootprint = {};
};

bool IsUnreachableSacredStoneDuplicate(EReliveLevelIds level, u32 path, u32 camera, const Guid& id);
std::vector<SacredStonePlacement> BuildSacredStonePlacements(EReliveLevelIds level, BinaryPath& path, u32 camera);
bool EnteredSacredStoneFootprint(const PSX_RECT& footprint, const FP_Point& before, const FP_Point& after);
s32 SacredStoneOrbCount(SacredStoneState state);
void SpawnSacredStoneVisual(const SacredStonePlacement& placement, const SacredStoneCheckpointHistory& history, BaseMap& map);

} // namespace AO
