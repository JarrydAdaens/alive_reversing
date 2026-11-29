#pragma once

#include "Animation.hpp"
#include "RescueProgress.hpp"
#include <array>

namespace AO {

class RescueTracker final
{
public:
    RescueTracker();
    void Render(OrderingTable& ot, const RescueAreaProgress& progress);

private:
    // The largest stock rescue chapter contains 28 Mudokons.
    static constexpr std::size_t kCapacity = 28;
    std::array<Animation, 3> mSprites;
    std::array<Poly_FT4, kCapacity> mIcons;
    Poly_G4 mBackground;
};

} // namespace AO
