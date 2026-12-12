#pragma once

#include "../relive_lib/Types.hpp"

namespace AO {

struct QuikSaveRandomState final
{
    u8 mGeneral = 0;
    u8 mSlog = 0;
    s16 mBeesNearAbe = 0;
};

} // namespace AO
