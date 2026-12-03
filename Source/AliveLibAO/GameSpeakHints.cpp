#include "GameSpeakHints.hpp"

#include "Abe.hpp"
#include "Elum.hpp"
#include "Input.hpp"
#include "../AliveLibAE/Input.hpp"
#include "../relive_lib/BaseMap.hpp"
#include "../relive_lib/Engine.hpp"
#include "../AliveLibAE/PsxRender.hpp"
#include "../relive_lib/data_conversion/AnimationConverter.hpp"

#include <SDL3/SDL.h>
#include <algorithm>

namespace AO {
namespace {

constexpr s16 kScaleDivisor = 2;
constexpr s16 kScreenWidth = 640;
constexpr s16 kScreenHeight = 240;
constexpr s16 kSpeechHalfWidth = 90;
constexpr s16 kChantHalfWidth = 44;
constexpr s16 kHeadGap = 6;
constexpr s16 kSpeechExtentAbove = 27;
constexpr s16 kSpeechExtentBelow = 31;
constexpr s16 kChantExtentAbove = 7;
constexpr s16 kChantExtentBelow = 8;

s16 ScaleOffset(s16 offset)
{
    return static_cast<s16>((offset + (offset < 0 ? -1 : 1)) / kScaleDivisor);
}
constexpr u64 kFadeInMs = 100;

struct SpeechHint
{
    const char_type* button;
    const char_type* abeLabel;
    const char_type* sligLabel;
    ::InputCommands command;
};

// The shared controller converter supplies these GameSpeak commands for the fixed
// face positions. AO's input conversion maps them to the controlled character's action.
using SpeechSet = std::array<SpeechHint, 4>;
constexpr SpeechSet kFirstSpeech{{
    {"Y", "Hello", "Hi", ::InputCommands::eGameSpeak1},
    {"X", "Follow", "Here, Boy", ::InputCommands::eGameSpeak2},
    {"B", "Angry", "Freeze", ::InputCommands::eGameSpeak4},
    {"A", "Wait", "Get Him", ::InputCommands::eGameSpeak3},
}};
constexpr SpeechSet kSecondSpeech{{
    {"Y", "Whistle 1", "Bullshit 1", ::InputCommands::eGameSpeak6},
    {"X", "Laugh", "Laugh", ::InputCommands::eGameSpeak8},
    {"B", "Fart", "Look Out", ::InputCommands::eGameSpeak7},
    {"A", "Whistle 2", "Bullshit 2", ::InputCommands::eGameSpeak5},
}};

Prim_RGB FadeColor(Prim_RGB color, float fade)
{
    return {
        static_cast<u8>(color.r * fade),
        static_cast<u8>(color.g * fade),
        static_cast<u8>(color.b * fade),
    };
}

} // namespace

GameSpeakHints::GameSpeakHints(ResourceManagerWrapper& resMan)
{
    mFontContext.LoadFontType(FontType::PauseMenu, resMan);
    // Give the HUD its own bright lettering and allow every glyph shade to fade.
    PalResource pal;
    pal.mPal = std::make_shared<AnimationPal>(*mFontContext.mFntResource.mCurPal);
    for (auto& color : pal.mPal->mPal)
    {
        if (!color.IsTransparent())
        {
            const u8 luminance = static_cast<u8>(150 + color.r / 3);
            color = {luminance, luminance, luminance, 255};
        }
    }
    mFont.Load(112, pal, &mFontContext);
    mUnclipped.SetRect({0, 0, 1, 1});
}

void GameSpeakHints::Reset()
{
    mActiveModifier = 0;
}

void GameSpeakHints::Render(OrderingTable& ot, const BaseMap& map, bool hasFocus)
{
    const auto& controller = ::Input();
    const u32 held = controller.mPads[0].mRawInput;
    const u32 modifier = held & (::InputCommands::eLeftGameSpeak | ::InputCommands::eRightGameSpeak);
    const bool singleModifier = modifier == ::InputCommands::eLeftGameSpeak || modifier == ::InputCommands::eRightGameSpeak;
    const bool chanting = (held & ::InputCommands::eChant) != 0;
    auto* character = sControlledCharacter;
    const bool controllingAbe = character && (character == gAbe || character == gElum);
    const bool controllingSlig = character && character->Type() == ReliveTypes::eSlig
        && character->GetPossessed();
    if (!hasFocus || !controller.IsJoyStickEnabled() || !controller.IsGamepadConnected()
        || (!singleModifier && !chanting) || gAttract || Input().IsDemoPlaying()
        || map.mCurrentLevel == EReliveLevelIds::eMenu || map.mCurrentLevel == EReliveLevelIds::eNone
        || map.GetActiveModal() || map.DirectCameraChangePending() || gNumCamSwappers != 0
        || (!controllingAbe && !controllingSlig)
        || character->GetDead() || character->mHealth <= FP_FromInteger(0))
    {
        Reset();
        return;
    }

    // Engine draws the character before the hint, so these are the sprite's
    // screen coordinates for the current animation frame.
    PSX_RECT sprite{};
    if (!character->GetDrawable() || !character->GetAnimation().GetRender()
        || character->mCurrentPath != map.mCurrentPath || character->mCurrentLevel != map.mCurrentLevel
        || character->Is_In_Current_Camera() != CameraPos::eCamCurrent_0)
    {
        Reset();
        return;
    }
    character->GetAnimation().Get_Frame_Rect(&sprite);

    if (sprite.x >= sprite.w || sprite.y >= sprite.h || sprite.w < 0
        || sprite.x >= kScreenWidth || sprite.h < 0 || sprite.y >= kScreenHeight)
    {
        Reset();
        return;
    }

    const s16 above = chanting ? kChantExtentAbove : kSpeechExtentAbove;
    const s16 below = chanting ? kChantExtentBelow : kSpeechExtentBelow;
    const s16 hintHalfWidth = chanting ? kChantHalfWidth : kSpeechHalfWidth;
    const s16 spriteCenter = static_cast<s16>((sprite.x + sprite.w) / 2);
    const s16 centerLimit = static_cast<s16>(kScreenWidth - hintHalfWidth);
    const s16 lowestCenter = static_cast<s16>(kScreenHeight - below);
    mOrigin = {
        std::clamp(spriteCenter, hintHalfWidth, centerLimit),
        static_cast<s16>(sprite.y - kHeadGap - below),
    };

    if (mOrigin.y < above)
    {
        // Near the top edge, put the hint next to the player's sprite. Its
        // full width must fit between the sprite and the edge of the screen.
        const s16 left = static_cast<s16>(sprite.x - kHeadGap - hintHalfWidth);
        const s16 right = static_cast<s16>(sprite.w + kHeadGap + hintHalfWidth);
        const bool fitsLeft = left >= hintHalfWidth;
        const bool fitsRight = right <= centerLimit;
        if (fitsLeft || fitsRight)
        {
            mOrigin.x = fitsRight && (!fitsLeft || sprite.x < kScreenWidth - sprite.w) ? right : left;
            mOrigin.y = std::clamp(sprite.y, above, lowestCenter);
        }
        else
        {
            mOrigin.y = static_cast<s16>(sprite.h + kHeadGap + above);
            if (mOrigin.y > lowestCenter)
            {
                Reset();
                return;
            }
        }
    }

    const u64 now = SDL_GetTicks();
    if (mActiveModifier == 0)
    {
        mVisibleSince = now;
    }
    mActiveModifier = chanting ? ::InputCommands::eChant : modifier;
    mFade = static_cast<float>(std::min(now - mVisibleSince, kFadeInMs)) / kFadeInMs;
    if (mFade == 0.0f)
    {
        return;
    }

    constexpr std::array<Point, 4> buttons{{{0, -17}, {-34, 0}, {34, 0}, {0, 17}}};
    constexpr std::array<Point, 4> labels{{{0, -51}, {-76, -5}, {76, -5}, {0, 40}}};
    const SpeechSet& speech = modifier == ::InputCommands::eLeftGameSpeak ? kFirstSpeech : kSecondSpeech;

    const Prim_RGB plaqueRim = controllingSlig ? Prim_RGB{91, 114, 107} : Prim_RGB{143, 111, 73};
    const Prim_RGB plaqueFace = controllingSlig ? Prim_RGB{24, 36, 34} : Prim_RGB{37, 29, 22};
    const Prim_RGB idleLabel = controllingSlig ? Prim_RGB{153, 163, 150} : Prim_RGB{155, 148, 127};

    mTriangleCount = 0;
    const bool previousScreenSpace = gFontDrawScreenSpace;
    gFontDrawScreenSpace = true;
    s32 offset = 0;
    // At this size the font's normal space advance would split short labels
    // apart, so use the same compact spacing for measurement and drawing.
    const auto glyphAdvance = [&](char_type glyph, FP scale)
    {
        if (glyph == ' ')
        {
            return 3;
        }
        const s32 width = mFont.MeasureCharacterWidth(glyph);
        return FP_GetExponent(FP_FromInteger(width) * scale) + 1;
    };
    const auto textWidth = [&](const char_type* text, FP scale)
    {
        s32 width = 0;
        for (const char_type* glyph = text; *glyph; ++glyph)
        {
            width += glyphAdvance(*glyph, scale);
        }
        return width - 1;
    };
    const auto drawText = [&](const char_type* text, Point pos, FP scale, Prim_RGB color)
    {
        const auto foreground = FadeColor(color, mFade);
        const bool fading = mFade < 1.0f;
        for (const char_type* glyph = text; *glyph; ++glyph)
        {
            if (*glyph != ' ')
            {
                const char_type letter[] = {*glyph, '\0'};
                offset = mFont.DrawString(ot, letter, pos.x, pos.y, fading ? relive::TBlendModes::eBlend_1 : relive::TBlendModes::eBlend_0,
                    fading, false, Layer::eLayer_Text_42, foreground.r, foreground.g, foreground.b, offset, scale, kScreenWidth, 0);
                if (!fading)
                {
                    offset = mFont.DrawString(ot, letter, pos.x + 1, pos.y + 1, relive::TBlendModes::eBlend_0,
                        false, false, Layer::eLayer_Text_42, 12, 8, 5, offset, scale, kScreenWidth, 0);
                }
            }
            pos.x = static_cast<s16>(pos.x + glyphAdvance(*glyph, scale));
        }
    };

    if (chanting)
    {
        const auto* label = controllingSlig ? "Depossess" : "Chant";
        const s16 halfWidth = controllingSlig ? 86 : 48;
        const Prim_RGB rim = controllingSlig ? plaqueRim : Prim_RGB{154, 118, 73};
        const Prim_RGB face = controllingSlig ? plaqueFace : Prim_RGB{39, 27, 21};
        const Prim_RGB color = controllingSlig ? idleLabel : Prim_RGB{166, 139, 93};
        Quad({static_cast<s16>(-halfWidth), 0}, {0, -14}, {halfWidth, 0}, {0, 14}, rim);
        Quad({static_cast<s16>(10 - halfWidth), 0}, {0, -11},
            {static_cast<s16>(halfWidth - 10), 0}, {0, 11}, face);
        const auto scale = FP_FromDouble(0.77 / kScaleDivisor);
        drawText(label, {static_cast<s16>(mOrigin.x - textWidth(label, scale) / 2),
                            static_cast<s16>(mOrigin.y - 4)}, scale, color);
    }
    else
    {
        if (controllingSlig)
        {
            DrawSligPlate();
        }
        else
        {
            DrawPlate();
        }
        for (std::size_t index = 0; index < speech.size(); ++index)
        {
            const SpeechHint& hint = speech[index];
            const bool pressed = (held & hint.command) != 0;
            DrawButton(buttons[index], pressed);

            const auto buttonScale = FP_FromDouble(0.83 / kScaleDivisor);
            Point buttonPos = ToScreen(buttons[index]);
            buttonPos.x = static_cast<s16>(buttonPos.x - textWidth(hint.button, buttonScale) / 2);
            buttonPos.y -= 5;
            drawText(hint.button, buttonPos, buttonScale, {165, 146, 119});

            const auto* label = controllingSlig ? hint.sligLabel : hint.abeLabel;
            const auto labelScale = FP_FromDouble(0.75 / kScaleDivisor);
            const s32 labelWidth = textWidth(label, labelScale);
            Point labelPos = ToScreen(labels[index]);
            if (index == 1)
            {
                labelPos.x = static_cast<s16>(labelPos.x - labelWidth);
            }
            else if (index != 2)
            {
                labelPos.x = static_cast<s16>(labelPos.x - labelWidth / 2);
            }
            // Express the plaque in the same local units as the backplate.
            const s16 left = static_cast<s16>((labelPos.x - mOrigin.x - 2) * kScaleDivisor);
            const s16 right = static_cast<s16>(left + (labelWidth + 4) * kScaleDivisor);
            const s16 top = static_cast<s16>((labelPos.y - mOrigin.y - 1) * kScaleDivisor);
            const s16 bottom = static_cast<s16>(top + 11 * kScaleDivisor);
            Quad({left, top}, {right, top}, {right, bottom}, {left, bottom}, plaqueRim);
            Quad({left, static_cast<s16>(top + kScaleDivisor)}, {right, static_cast<s16>(top + kScaleDivisor)},
                {right, static_cast<s16>(bottom - kScaleDivisor)}, {left, static_cast<s16>(bottom - kScaleDivisor)}, plaqueFace);
            const Prim_RGB labelColor = pressed ? Prim_RGB{168, 137, 80} : idleLabel;
            drawText(label, labelPos, labelScale, labelColor);
        }
    }
    gFontDrawScreenSpace = previousScreenSpace;

    // An ordering-table layer is a stack. Submit the plate and its details in reverse.
    for (std::size_t index = mTriangleCount; index > 0; --index)
    {
        ot.Add(Layer::eLayer_Menu_41, &mTriangles[index - 1]);
    }
    ot.Add(Layer::eLayer_Menu_41, &mUnclipped);
}

void GameSpeakHints::DrawPlate()
{
    constexpr auto diamond = [](s16 radiusX, s16 radiusY)
    {
        return std::array<Point, 4>{{
            {0, static_cast<s16>(-radiusY)},
            {static_cast<s16>(radiusX), 0},
            {0, static_cast<s16>(radiusY)},
            {static_cast<s16>(-radiusX), 0},
        }};
    };
    constexpr auto rim = diamond(72, 37);
    constexpr auto edge = diamond(67, 34);
    constexpr auto face = diamond(59, 29);
    constexpr std::array<Prim_RGB, 4> rimColors{{{128, 104, 69}, {60, 44, 31}, {83, 65, 44}, {149, 123, 83}}};
    constexpr std::array<Prim_RGB, 4> edgeColors{{{81, 70, 51}, {114, 95, 62}, {89, 74, 45}, {68, 55, 40}}};

    for (std::size_t side = 0; side < rim.size(); ++side)
    {
        const std::size_t next = (side + 1) % rim.size();
        Quad(rim[side], rim[next], edge[next], edge[side], rimColors[side]);
        Quad(edge[side], edge[next], face[next], face[side], edgeColors[side]);
        Triangle(face[side], face[next], {0, 0}, {69, 66, 55}, {55, 57, 48}, {38, 39, 33});
    }

    // Short, uneven cuts give the beveled stone its own worn surface.
    for (s16 cut = 1; cut <= 8; ++cut)
    {
        const s16 dx = static_cast<s16>(cut * 7);
        const s16 dy = static_cast<s16>(36 - cut * 4);
        Triangle({static_cast<s16>(-dx), static_cast<s16>(-dy)},
            {static_cast<s16>(-dx - 5), static_cast<s16>(-dy + 2)},
            {static_cast<s16>(-dx + 2), static_cast<s16>(-dy + 1)},
            {41, 33, 22}, {68, 57, 34}, {144, 116, 76});
        Triangle({static_cast<s16>(dx), static_cast<s16>(dy)},
            {static_cast<s16>(dx + 4), static_cast<s16>(dy - 2)},
            {static_cast<s16>(dx - 3), static_cast<s16>(dy - 1)},
            {24, 23, 19}, {50, 41, 29}, {105, 86, 60});
    }
}

void GameSpeakHints::DrawSligPlate()
{
    // A chamfered steel housing with a recessed seam around the face.
    const auto plate = [](s16 width, s16 height, s16 tipX, s16 tipY)
    {
        return std::array<Point, 8>{{
            {static_cast<s16>(-tipX), static_cast<s16>(-height)},
            {static_cast<s16>(tipX), static_cast<s16>(-height)},
            {static_cast<s16>(width), static_cast<s16>(-tipY)},
            {static_cast<s16>(width), static_cast<s16>(tipY)},
            {static_cast<s16>(tipX), static_cast<s16>(height)},
            {static_cast<s16>(-tipX), static_cast<s16>(height)},
            {static_cast<s16>(-width), static_cast<s16>(tipY)},
            {static_cast<s16>(-width), static_cast<s16>(-tipY)},
        }};
    };
    const auto rim = plate(73, 38, 18, 9);
    const auto recess = plate(66, 33, 16, 8);
    const auto face = plate(61, 29, 15, 6);
    constexpr std::array<Prim_RGB, 8> steel{{
        {128, 141, 135}, {95, 112, 109}, {70, 85, 85}, {46, 63, 65},
        {52, 67, 68}, {67, 82, 80}, {82, 97, 91}, {116, 130, 120},
    }};
    constexpr std::array<Prim_RGB, 8> enamel{{
        {61, 76, 70}, {74, 81, 66}, {55, 64, 54}, {53, 65, 61},
        {56, 70, 65}, {64, 71, 56}, {61, 70, 57}, {79, 86, 70},
    }};

    for (std::size_t side = 0; side < rim.size(); ++side)
    {
        const std::size_t next = (side + 1) % rim.size();
        Quad(rim[side], rim[next], recess[next], recess[side], steel[side]);
        Quad(recess[side], recess[next], face[next], face[side], {20, 27, 24});
        Triangle(face[side], face[next], {0, 0},
            enamel[side], enamel[next], {35, 46, 43});
    }

    const auto at = [](s16 x, s16 y) -> Point { return {x, y}; };

    // Oil has collected in separate pools along the seams below the fasteners.
    Triangle(at(-55, 14), at(-38, 24), at(-18, 19), {34, 40, 28}, {32, 36, 26}, {53, 55, 37});
    Triangle(at(23, 23), at(47, 12), at(16, 9), {34, 38, 26}, {30, 37, 31}, {55, 60, 40});
    Triangle(at(-19, -27), at(5, -27), at(-12, -10), {27, 36, 26}, {40, 44, 29}, {58, 66, 48});
    Triangle(at(33, -19), at(51, -9), at(15, -7), {44, 50, 31}, {33, 42, 32}, {60, 64, 42});

    constexpr std::array<Point, 8> fasteners{{
        {-11, -35}, {11, -35}, {69, -4}, {69, 4},
        {11, 35}, {-11, 35}, {-69, 4}, {-69, -4},
    }};
    for (const Point fastener : fasteners)
    {
        const s16 x = fastener.x;
        const s16 y = fastener.y;
        const Point top = at(x, y - 3);
        const Point right = at(x + 4, y);
        const Point bottom = at(x, y + 3);
        const Point left = at(x - 4, y);
        const Point center = at(x, y);
        Triangle(top, right, center, {182, 183, 156}, {52, 62, 58}, {133, 139, 120});
        Triangle(top, center, left, {182, 183, 156}, {133, 139, 120}, {111, 120, 109});
        Triangle(left, center, bottom, {88, 98, 92}, {107, 117, 103}, {23, 31, 31});
        Triangle(right, bottom, center, {52, 62, 58}, {23, 31, 31}, {107, 117, 103});
    }

    // Short irregular scratches expose bare metal through the dark finish.
    Triangle(at(-47, -16), at(-40, -20), at(-31, -23), {32, 42, 39}, {159, 162, 136}, {64, 77, 66});
    Triangle(at(-37, -12), at(-28, -17), at(-20, -18), {32, 41, 35}, {127, 145, 127}, {57, 67, 57});
    Triangle(at(32, 17), at(42, 13), at(53, 7), {34, 43, 41}, {133, 151, 133}, {71, 87, 76});
    Triangle(at(28, 10), at(37, 6), at(44, 4), {37, 47, 45}, {110, 125, 106}, {55, 69, 63});

    // The narrow vent louvers leave a little of the darker housing exposed between buttons.
    constexpr std::array<s16, 3> vents{{-5, 0, 5}};
    for (s16 y : vents)
    {
        Quad(at(-11, y), at(11, y), at(9, y + 2), at(-13, y + 2), {20, 27, 25});
        Triangle(at(-13, y + 2), at(9, y + 2), at(-11, y + 3),
            {106, 119, 99}, {62, 75, 65}, {65, 82, 70});
    }
}

void GameSpeakHints::DrawButton(Point center, bool pressed)
{
    constexpr std::array<Point, 12> circle{{
        {0, -100}, {50, -87}, {87, -50}, {100, 0}, {87, 50}, {50, 87},
        {0, 100}, {-50, 87}, {-87, 50}, {-100, 0}, {-87, -50}, {-50, -87},
    }};
    const auto perimeter = [&](std::size_t vertex, s16 width, s16 height) -> Point
    {
        return {
            static_cast<s16>(center.x + circle[vertex].x * width / 100),
            static_cast<s16>(center.y + circle[vertex].y * height / 100),
        };
    };
    const Prim_RGB centerColor = pressed ? Prim_RGB{148, 83, 29} : Prim_RGB{115, 70, 62};
    const Prim_RGB shine = pressed ? Prim_RGB{246, 179, 69} : Prim_RGB{152, 106, 90};
    const Prim_RGB shadow = pressed ? Prim_RGB{71, 44, 16} : Prim_RGB{32, 19, 20};
    const Prim_RGB rim = pressed ? Prim_RGB{213, 148, 51} : Prim_RGB{66, 42, 34};

    for (std::size_t side = 0; side < circle.size(); ++side)
    {
        const std::size_t next = (side + 1) % circle.size();
        const Point inner = perimeter(side, 13, 7);
        const Point nextInner = perimeter(next, 13, 7);
        Quad(perimeter(side, 17, 9), perimeter(next, 17, 9), nextInner, inner, rim);
        Triangle(center, inner, nextInner, centerColor,
            circle[side].y < 0 ? shine : shadow,
            circle[next].y < 0 ? shine : shadow);
    }
}

GameSpeakHints::Point GameSpeakHints::ToScreen(Point point) const
{
    return {
        static_cast<s16>(mOrigin.x + ScaleOffset(point.x)),
        static_cast<s16>(mOrigin.y + ScaleOffset(point.y)),
    };
}

void GameSpeakHints::Triangle(Point a, Point b, Point c, Prim_RGB aColor, Prim_RGB bColor, Prim_RGB cColor)
{
    if (mTriangleCount >= mTriangles.size())
    {
        return;
    }

    auto& tri = mTriangles[mTriangleCount++];
    const bool fading = mFade < 1.0f;
    tri.SetSemiTransparent(fading);
    tri.SetBlendMode(fading ? relive::TBlendModes::eBlend_1 : relive::TBlendModes::None);
    aColor = FadeColor(aColor, mFade);
    bColor = FadeColor(bColor, mFade);
    cColor = FadeColor(cColor, mFade);
    a = ToScreen(a);
    b = ToScreen(b);
    c = ToScreen(c);
    tri.SetXY0(a.x, a.y);
    tri.SetXY1(b.x, b.y);
    tri.SetXY2(c.x, c.y);
    tri.SetRGB0(aColor.r, aColor.g, aColor.b);
    tri.SetRGB1(bColor.r, bColor.g, bColor.b);
    tri.SetRGB2(cColor.r, cColor.g, cColor.b);
}

void GameSpeakHints::Quad(Point a, Point b, Point c, Point d, Prim_RGB color)
{
    Triangle(a, b, c, color, color, color);
    Triangle(a, c, d, color, color, color);
}

} // namespace AO
