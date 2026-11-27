#pragma once

#include "../relive_lib/Font.hpp"

#include <array>

class BaseMap;

namespace AO {

class GameSpeakHints final
{
public:
    explicit GameSpeakHints(ResourceManagerWrapper& resMan);

    void Reset();
    void Render(OrderingTable& ot, const BaseMap& map, bool hasFocus);

private:
    struct Point
    {
        s16 x;
        s16 y;
    };

    void DrawPlate();
    void DrawSligPlate();
    Point ToScreen(Point point) const;
    void DrawButton(Point center, bool pressed);
    void Triangle(Point a, Point b, Point c, Prim_RGB aColor, Prim_RGB bColor, Prim_RGB cColor);
    void Quad(Point a, Point b, Point c, Point d, Prim_RGB color);

    FontContext mFontContext;
    AliveFont mFont;
    Prim_ScissorRect mUnclipped;
    std::array<Poly_G3, 256> mTriangles;
    std::size_t mTriangleCount = 0;
    u32 mActiveModifier = 0;
    u64 mVisibleSince = 0;
    float mFade = 0.0f;
    Point mOrigin{};
};

} // namespace AO
