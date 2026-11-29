#pragma once

#include "RescueProgress.hpp"
#include "SacredStoneCheckpoints.hpp"

namespace AO {

struct ModTimeline final
{
    RescueProgressSnapshot mRescueProgress;
    SacredStoneCheckpointHistory mSacredStones;
};

} // namespace AO
