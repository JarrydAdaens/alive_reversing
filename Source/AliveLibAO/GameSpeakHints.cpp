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

constexpr s16 kCenterX = 477;
constexpr s16 kCenterY = 151;
constexpr u64 kFadeInMs = 100;

struct SpeechHint
{
    const char_type* button;
    const char_type* label;
    ::InputCommands command;
};

// The shared controller converter supplies these GameSpeak commands for the fixed
// face positions. AO's input conversion then supplies the corresponding Abe action.
using SpeechSet = std::array<SpeechHint, 4>;
constexpr SpeechSet kFirstSpeech{{
    {"Y", "Hello", ::InputCommands::eGameSpeak1},
    {"X", "Follow", ::InputCommands::eGameSpeak2},
    {"B", "Angry", ::InputCommands::eGameSpeak4},
    {"A", "Wait", ::InputCommands::eGameSpeak3},
}};
constexpr SpeechSet kSecondSpeech{{
    {"Y", "Whistle 1", ::InputCommands::eGameSpeak6},
    {"X", "Laugh", ::InputCommands::eGameSpeak8},
    {"B", "Fart", ::InputCommands::eGameSpeak7},
    {"A", "Whistle 2", ::InputCommands::eGameSpeak5},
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
    const bool controllingAbe = sControlledCharacter == gAbe || (gElum && sControlledCharacter == gElum);
    if (!hasFocus || !controller.IsJoyStickEnabled() || !controller.IsGamepadConnected()
        || (!singleModifier && !chanting) || gAttract || Input().IsDemoPlaying()
        || map.mCurrentLevel == EReliveLevelIds::eMenu || map.mCurrentLevel == EReliveLevelIds::eNone
        || map.GetActiveModal() || map.DirectCameraChangePending() || gNumCamSwappers != 0
        || !gAbe || gAbe->GetDead() || gAbe->mHealth <= FP_FromInteger(0) || !controllingAbe)
    {
        Reset();
        return;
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

    constexpr std::array<Point, 4> buttons{{
        {kCenterX, kCenterY - 17}, {kCenterX - 34, kCenterY},
        {kCenterX + 34, kCenterY}, {kCenterX, kCenterY + 17},
    }};
    constexpr std::array<Point, 4> labels{{
        {kCenterX, kCenterY - 51}, {kCenterX - 76, kCenterY - 5},
        {kCenterX + 76, kCenterY - 5}, {kCenterX, kCenterY + 40},
    }};
    const SpeechSet& speech = modifier == ::InputCommands::eLeftGameSpeak ? kFirstSpeech : kSecondSpeech;

    mTriangleCount = 0;
    const bool previousScreenSpace = gFontDrawScreenSpace;
    gFontDrawScreenSpace = true;
    s32 offset = 0;
    const auto drawText = [&](const char_type* text, s32 x, s16 y, FP scale, Prim_RGB color)
    {
        const auto foreground = FadeColor(color, mFade);
        const bool fading = mFade < 1.0f;
        offset = mFont.DrawString(ot, text, x, y, fading ? relive::TBlendModes::eBlend_1 : relive::TBlendModes::eBlend_0,
            fading, false, Layer::eLayer_Text_42, foreground.r, foreground.g, foreground.b, offset, scale, 640, 0);
        if (!fading)
        {
            offset = mFont.DrawString(ot, text, x + 2, y + 1, relive::TBlendModes::eBlend_0,
                false, false, Layer::eLayer_Text_42, 12, 8, 5, offset, scale, 640, 0);
        }
    };

    if (chanting)
    {
        constexpr Point top{kCenterX, kCenterY - 14};
        constexpr Point bottom{kCenterX, kCenterY + 14};
        Quad({kCenterX - 48, kCenterY}, top, {kCenterX + 48, kCenterY}, bottom, {154, 118, 73});
        Quad({kCenterX - 38, kCenterY}, {kCenterX, kCenterY - 11},
            {kCenterX + 38, kCenterY}, {kCenterX, kCenterY + 11}, {39, 27, 21});
        const auto scale = FP_FromDouble(0.77);
        const s32 width = mFont.MeasureScaledTextWidth("Chant", scale);
        drawText("Chant", kCenterX - width / 2, kCenterY - 5, scale, {166, 139, 93});
    }
    else
    {
        DrawPlate();
        for (std::size_t index = 0; index < speech.size(); ++index)
        {
            const SpeechHint& hint = speech[index];
            const bool pressed = (held & hint.command) != 0;
            DrawButton(buttons[index], pressed);

            const auto buttonScale = FP_FromDouble(0.83);
            const s32 buttonX = buttons[index].x - mFont.MeasureScaledTextWidth(hint.button, buttonScale) / 2;
            drawText(hint.button, buttonX, buttons[index].y - 6, buttonScale, {165, 146, 119});

            const auto labelScale = FP_FromDouble(0.75);
            const s32 labelWidth = mFont.MeasureScaledTextWidth(hint.label, labelScale);
            s32 labelX = labels[index].x - labelWidth / 2;
            if (index == 1)
            {
                labelX = labels[index].x - labelWidth;
            }
            else if (index == 2)
            {
                labelX = labels[index].x;
            }
            const s16 labelY = labels[index].y;
            const s16 left = static_cast<s16>(labelX - 5);
            const s16 right = static_cast<s16>(labelX + labelWidth + 5);
            const s16 top = static_cast<s16>(labelY - 2);
            const s16 bottom = static_cast<s16>(labelY + 12);
            Quad({left, top}, {right, top}, {right, bottom}, {left, bottom}, {143, 111, 73});
            Quad({left, static_cast<s16>(top + 1)}, {right, static_cast<s16>(top + 1)},
                {right, static_cast<s16>(bottom - 1)}, {left, static_cast<s16>(bottom - 1)}, {37, 29, 22});
            const Prim_RGB labelColor = pressed ? Prim_RGB{168, 137, 80} : Prim_RGB{155, 148, 127};
            drawText(hint.label, labelX, labelY, labelScale, labelColor);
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
            {kCenterX, static_cast<s16>(kCenterY - radiusY)},
            {static_cast<s16>(kCenterX + radiusX), kCenterY},
            {kCenterX, static_cast<s16>(kCenterY + radiusY)},
            {static_cast<s16>(kCenterX - radiusX), kCenterY},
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
        Triangle(face[side], face[next], {kCenterX, kCenterY}, {69, 66, 55}, {55, 57, 48}, {38, 39, 33});
    }

    // Short, uneven cuts give the beveled stone its own worn surface.
    for (s16 cut = 1; cut <= 8; ++cut)
    {
        const s16 dx = static_cast<s16>(cut * 7);
        const s16 dy = static_cast<s16>(36 - cut * 4);
        Triangle({static_cast<s16>(kCenterX - dx), static_cast<s16>(kCenterY - dy)},
            {static_cast<s16>(kCenterX - dx - 5), static_cast<s16>(kCenterY - dy + 2)},
            {static_cast<s16>(kCenterX - dx + 2), static_cast<s16>(kCenterY - dy + 1)},
            {41, 33, 22}, {68, 57, 34}, {144, 116, 76});
        Triangle({static_cast<s16>(kCenterX + dx), static_cast<s16>(kCenterY + dy)},
            {static_cast<s16>(kCenterX + dx + 4), static_cast<s16>(kCenterY + dy - 2)},
            {static_cast<s16>(kCenterX + dx - 3), static_cast<s16>(kCenterY + dy - 1)},
            {24, 23, 19}, {50, 41, 29}, {105, 86, 60});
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
