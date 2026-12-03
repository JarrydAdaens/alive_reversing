#pragma once

// Included only by the disposable regression build. Input events use the same
// SDL queue and binding path as keyboard events from the window.
#include "GameObjects/TimedMine.hpp"
#include "GameObjects/GroundExplosion.hpp"
#include <cstdlib>

namespace
{
bool TimedMineFixture(BaseMap& map)
{
    if (GetGameType() != GameType::eAo || !std::getenv("RELIVE_TIMED_MINE_FIXTURE"))
    {
        return false;
    }

    enum class Phase
    {
        Prepare, Crouch, Slap, Watch
    };
    static Phase phase = Phase::Prepare;
    static u32 steps = 0;
    static u32 inputStep = 0;
    static u32 armedDeadline = 0;
    static u32 interactionStep = 0;
    static bool movedAway = false;
    static bool observedExplosion = false;
    static std::ofstream trace("timed-mine-trace.txt");
    static const char* pendingCapture = nullptr;

    if (pendingCapture)
    {
        std::vector<u8> pixels;
        s32 width = 0, height = 0;
        if (IRenderer::GetRenderer()->TakeCapture(pixels, width, height))
        {
            SDL_Surface* surface = SDL_CreateSurfaceFrom(width, height, SDL_PIXELFORMAT_RGBA32,
                pixels.data(), width * 4);
            if (!surface || !SDL_SaveBMP(surface, pendingCapture))
            {
                trace << "frame_capture_failed file=" << pendingCapture << std::endl;
            }
            SDL_DestroySurface(surface);
            pendingCapture = nullptr;
        }
    }

    if (map.mCurrentLevel == EReliveLevelIds::eMenu || map.mPendingSaveRestore || gNumCamSwappers
        || map.mCamState != BaseMap::CamChangeStates::eInactive_0 || !AO::gAbe)
    {
        return false;
    }

    auto key = [&](SDL_Scancode code, bool down)
    {
        SDL_Event event{};
        event.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
        event.key.scancode = code;
        trace << "input step=" << steps << " frame=" << sGnFrame << " scancode=" << code
              << " down=" << down << std::endl;
        return SDL_PushEvent(&event);
    };

    const TimedMine* mine = nullptr;
    bool explosion = false;
    for (s32 i = 0; i < gBaseGameObjects->Size(); ++i)
    {
        auto* object = gBaseGameObjects->ItemAt(i);
        if (object && !object->GetDead())
        {
            if (auto* candidate = dynamic_cast<TimedMine*>(object);
                candidate && FP_GetExponent(candidate->mXPos) == 2492 && FP_GetExponent(candidate->mYPos) == 798)
            {
                mine = candidate;
            }
            if (auto* blast = dynamic_cast<GroundExplosion*>(object);
                blast && FP_GetExponent(blast->mXPos) == 2492 && FP_GetExponent(blast->mYPos) == 798)
            {
                explosion = true;
            }
        }
    }
    ++steps;

    auto& abe = *AO::gAbe;
    auto sample = [&](const char* label)
    {
        trace << label << " step=" << steps << " frame=" << sGnFrame
              << " level=" << static_cast<s16>(map.mCurrentLevel) << " path=" << map.mCurrentPath
              << " camera=" << map.mCurrentCamera << " abe_x=" << FP_GetExponent(abe.mXPos)
              << " abe_y=" << FP_GetExponent(abe.mYPos) << " motion=" << static_cast<s16>(abe.mCurrentMotion)
              << " health=" << abe.mHealth.fpValue << " mine=" << (mine != nullptr)
              << " armed=" << (mine && mine->mSlappedMine)
              << " deadline=" << (mine ? mine->mExplosionTimer : 0) << " blast=" << explosion << std::endl;
    };

    if (steps > 200)
    {
        sample("timeout");
        trace << "RESULT unproven" << std::endl;
        return true;
    }

    using Motion = AO::eAbeMotions;
    switch (phase)
    {
    case Phase::Prepare:
        if (!mine || map.mCurrentPath != 1 || map.mCurrentCamera != 3)
        {
            sample("incorrect_fixture");
            trace << "RESULT unproven" << std::endl;
            return true;
        }
        if (abe.mCurrentMotion == Motion::Motion_0_Idle)
        {
            // Legacy named fixtures can arrive at the correct position without
            // a populated floor pointer. Bind Abe to the actual authored floor.
            FP hitX{}, hitY{};
            if (!gCollisions->Raycast(abe.mXPos, abe.mYPos - FP_FromInteger(12),
                    abe.mXPos, abe.mYPos + FP_FromInteger(12),
                    &abe.BaseAliveGameObjectCollisionLine, &hitX, &hitY, kFgFloor))
            {
                sample("missing_floor");
                trace << "RESULT unproven" << std::endl;
                return true;
            }
            abe.mYPos = hitY;
            abe.BaseAliveGameObjectLastLineYPos = hitY;
            sample("start");
            if (!key(SDL_SCANCODE_DOWN, true))
                return true;
            phase = Phase::Crouch;
        }
        break;
    case Phase::Crouch:
        if (abe.mCurrentMotion == Motion::Motion_19_CrouchIdle)
        {
            if (!key(SDL_SCANCODE_DOWN, false) || !key(SDL_SCANCODE_LCTRL, true))
                return true;
            inputStep = steps;
            phase = Phase::Slap;
        }
        break;
    case Phase::Slap:
        if (steps == inputStep + 2 && !key(SDL_SCANCODE_LCTRL, false))
            return true;
        if (!interactionStep && abe.mCurrentMotion == Motion::Motion_127_SlapBomb)
        {
            sample("slap");
            IRenderer::GetRenderer()->RequestCapture();
            pendingCapture = "before-contact.bmp";
            interactionStep = steps;
        }
        if (mine && mine->mSlappedMine)
        {
            sample("armed");
            armedDeadline = mine->mExplosionTimer;
            phase = Phase::Watch;
        }
        break;
    case Phase::Watch:
        if (!movedAway && abe.mCurrentMotion == Motion::Motion_19_CrouchIdle)
        {
            if (!key(SDL_SCANCODE_LEFT, true))
                return true;
            inputStep = steps;
            movedAway = true;
        }
        if (movedAway && steps == inputStep + 40 && !key(SDL_SCANCODE_LEFT, false))
            return true;
        if (explosion && !observedExplosion)
        {
            sample("explosion");
            IRenderer::GetRenderer()->RequestCapture();
            pendingCapture = "explosion.bmp";
            observedExplosion = sGnFrame == armedDeadline + 1 || sGnFrame == armedDeadline;
        }
        if (sGnFrame >= armedDeadline + 12)
        {
            sample("continued");
            trace << (observedExplosion && movedAway && abe.mHealth > FP_FromInteger(0) ? "RESULT pass" : "RESULT fail") << std::endl;
            return true;
        }
        break;
    }
    return false;
}
}
