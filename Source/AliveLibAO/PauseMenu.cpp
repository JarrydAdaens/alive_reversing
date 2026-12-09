#include "stdafx_ao.h"
#include "Input.hpp"
#include "Midi.hpp"
#include "PauseMenu.hpp"
#include "ControllerRecording.hpp"
#include "Sys.hpp"
#include "../relive_lib/Primitives.hpp"
#include "../relive_lib/PsxDisplay.hpp"
#include "SaveGame.hpp"
#include "QuikSave.hpp"
#include "StringFormatters.hpp"
#include "../relive_lib/GameObjects/ScreenManager.hpp"
#include "Sound.hpp"
#include "../AliveLibAE/stdlib.hpp"
#include "Sfx.hpp"
#include "../AliveLibAE/Input.hpp"
#include "Map.hpp"
#include "GameAutoPlayer.hpp"
#include "DDCheat.hpp"
#include "PathDataExtensions.hpp"
#include <algorithm>

// Set by Sys.cpp on F5/F6, shared with AE's quicksave (Source/AliveLibAE/PauseMenu.hpp).
extern bool gQuicksave_SaveNextFrame;
extern bool gQuicksave_LoadNextFrame;

namespace AO {

PauseMenu* gPauseMenu = nullptr;

PauseMenu::PauseMenu(ResourceManagerWrapper& resMan, BaseMap& map)
    : BaseAnimatedWithPhysicsGameObject(0, resMan, map)
{
    // The pause object survives quick loads and checkpoint restores within a game.
    QuikSave::ClearSession();
    gQuicksave_SaveNextFrame = false;
    gQuicksave_LoadNextFrame = false;

    SetType(ReliveTypes::ePauseMenu);
    SetUpdateDelay(25);

    SetDrawable(false);
    SetSurviveDeathReset(true);

    gObjListDrawables->Push_Back(this);
    mPal = resMan.LoadPal(PalId::MainMenuFont_PauseMenu);
    mFontContext.LoadFontType(FontType::PauseMenu, mResMan);
    field_E4_font.Load(175, mPal, &mFontContext);
    mRecordingFont.Load(12, mPal, &mFontContext);
    field_11C = 0;
    gDisableFontFlicker = false;
}

PauseMenu::~PauseMenu()
{
    SetDrawable(false);
    gObjListDrawables->Remove_Item(this);
}

void PauseMenu::VScreenChanged()
{
    if (mMap.mNextLevel == EReliveLevelIds::eCredits)
    {
        SetDead(true);
    }
}

struct saveName final
{
    char_type characters[26];
};
saveName saveNameBuffer_5080C6 = {};

const char_type* gLevelNames_4CE1D4[20] = {
    "¸",
    "RuptureFarms",
    "Monsaic Lines",
    "Paramonia",
    "Paramonian Temple",
    "Stockyard Escape",
    "Stockyards",
    "",
    "Scrabania",
    "Scrabanian Temple",
    "",
    "",
    "The Boardroom",
    "RuptureFarms II",
    "Paramonian Nest",
    "Scrabanian Nest",
    "Rescue Zulag 1",
    "Rescue Zulag 2",
    "Rescue Zulag 3",
    "Rescue Zulag 4"};

enum PauseMenuPages
{
    ePause_0 = 0,
    eSave_1 = 1,
    eControls_2 = 2,
    eQuit_3 = 3,
    eQuikSaveRelease,
    eGamepadSave,
    eNamedSaveRelease
};

#if ORIGINAL_PS1_BEHAVIOR
static constexpr u32 kPauseSelectInputs = InputCommands::eUnPause_OrConfirm;
#else
static constexpr u32 kPauseSelectInputs =
    InputCommands::eHop | InputCommands::eThrowItem | InputCommands::eUnPause_OrConfirm | InputCommands::eDoAction | InputCommands::eBack;
#endif

enum class PauseOption : s16
{
    eContinue,
    eQuikSave,
    eQuikLoad,
    eSave,
    eControls,
    eRestartPath,
    eQuit
};

static bool PauseOptionEnabled(PauseOption option, bool manualQuikSave)
{
    switch (option)
    {
        case PauseOption::eQuikSave: return manualQuikSave;
        case PauseOption::eQuikLoad: return manualQuikSave && QuikSave::HasManualSave();
        case PauseOption::eRestartPath: return QuikSave::HasCheckpoint();
        default: return true;
    }
}

static s16 MovePauseSelection(s16 selection, s16 direction, bool manualQuikSave)
{
    constexpr s16 optionCount = static_cast<s16>(PauseOption::eQuit) + 1;
    do
    {
        selection = static_cast<s16>((selection + direction + optionCount) % optionCount);
    } while (!PauseOptionEnabled(static_cast<PauseOption>(selection), manualQuikSave));
    return selection;
}

void PauseMenu::UpdateGamepadSave()
{
    if (Input().IsAnyPressed(InputCommands::eBack))
    {
        if (mConfirmOverwrite)
        {
            mConfirmOverwrite = false;
        }
        else
        {
            field_126_page = PauseMenuPages::ePause_0;
        }
        mNamedSaveFailed = false;
        SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 40, 2400);
        return;
    }

    if (Input().IsAnyPressed(InputCommands::eUnPause_OrConfirm))
    {
        if (mGamepadSaveIndex != 0 && !mConfirmOverwrite)
        {
            mConfirmOverwrite = true;
            return;
        }
        if (SaveGame::SaveToFile(mGamepadSaveNames[mGamepadSaveIndex].c_str()))
        {
            field_126_page = PauseMenuPages::eNamedSaveRelease;
            SfxPlayMono(relive::SoundEffects::IngameTransition, 90);
        }
        else
        {
            mNamedSaveFailed = true;
            SfxPlayMono(relive::SoundEffects::ElectricZap, 0);
        }
        return;
    }

    if (mConfirmOverwrite)
    {
        return;
    }

    if (Input().IsAnyPressed(InputCommands::eLeft | InputCommands::eUp) && mGamepadSaveIndex > 0)
    {
        --mGamepadSaveIndex;
    }
    else if (Input().IsAnyPressed(InputCommands::eRight | InputCommands::eDown)
             && mGamepadSaveIndex + 1 < mGamepadSaveNames.size())
    {
        ++mGamepadSaveIndex;
    }
    else
    {
        return;
    }
    mNamedSaveFailed = false;
    SFX_Play_Pitch(relive::SoundEffects::MenuNavigation, 45, 400);
}

void PauseMenu::VUpdate()
{
    if (!mResMan.AllowsOddyseeManualQuikSave())
    {
        gQuicksave_SaveNextFrame = false;
        gQuicksave_LoadNextFrame = false;
    }
    else if ((gQuicksave_SaveNextFrame || gQuicksave_LoadNextFrame) && QuikSave::CanUseQuikSave(mMap))
    {
        if (gQuicksave_SaveNextFrame)
        {
            gQuicksave_SaveNextFrame = false;
            QuikSave::DoQuicksave(mMap);
        }
        else if (gQuicksave_LoadNextFrame)
        {
            gQuicksave_LoadNextFrame = false;
            QuikSave::LoadManualSave(mMap);
            return;
        }
    }

    if (Input().IsAnyPressed(InputCommands::ePause))
    {
        SND_StopAll();
        SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 40, 2400);
        SetDrawable(true);
        field_11C = 1;
        field_124 = 0;
        field_126_page = PauseMenuPages::ePause_0;
        field_11E_selected_glow = 52;
        field_120_selected_glow_counter = 8;

        // The pause menu runs in VModalUpdate until it's closed
        if (auto* controller = mResMan.ControllerRecording(); controller && controller->IsRecording())
        {
            controller->SuspendInput();
            mRecordingPauseTicks = SYS_GetTicks();
        }
        StartModal();
    }
}

ModalState PauseMenu::VModalUpdate()
{
    gDisableFontFlicker = true;

    for (s32 idx = 0; idx < gObjListDrawables->Size(); idx++)
    {
        auto pObjIter = gObjListDrawables->ItemAt(idx);
        if (!pObjIter)
        {
            break;
        }
        if (!pObjIter->GetDead())
        {
            if (pObjIter->GetDrawable())
            {
                pObjIter->VRender(gPsxDisplay.mDrawEnv.mOrderingTable);
            }
        }
    }
    gScreenManager->VRender(gPsxDisplay.mDrawEnv.mOrderingTable);
    gPsxDisplay.RenderOrderingTable();
    Input().Update(GetGameAutoPlayer());

    if (field_120_selected_glow_counter > 0)
    {
        field_11E_selected_glow += 8;
    }

    if (field_11E_selected_glow <= 100 || field_120_selected_glow_counter <= 0)
    {
        if (field_120_selected_glow_counter <= 0)
        {
            field_11E_selected_glow -= 8;
            if (field_11E_selected_glow < 52)
            {
                field_120_selected_glow_counter = -field_120_selected_glow_counter;
                field_11E_selected_glow += field_120_selected_glow_counter;
            }
        }
    }
    else
    {
        field_120_selected_glow_counter = -field_120_selected_glow_counter;
        field_11E_selected_glow += field_120_selected_glow_counter;
    }

    switch (field_126_page)
    {
        case PauseMenuPages::ePause_0:
        {
            if (Input().IsAnyPressed(InputCommands::eCheatMode | InputCommands::eDown))
            {
                field_124 = MovePauseSelection(field_124, 1, mResMan.AllowsOddyseeManualQuikSave());
                SFX_Play_Pitch(relive::SoundEffects::MenuNavigation, 45, 400);
            }

            if (Input().IsAnyPressed(InputCommands::eUp))
            {
                field_124 = MovePauseSelection(field_124, -1, mResMan.AllowsOddyseeManualQuikSave());
                SFX_Play_Pitch(relive::SoundEffects::MenuNavigation, 45, 400);
            }

#if ORIGINAL_PS1_BEHAVIOR // OG Change - Pause Menu controls like PS1
            if (Input().IsAnyPressed(InputCommands::ePause))
            {
                field_11C = 0;
                SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 40, 2400);
                SND_Restart(mMap);
                break;
            }

            const bool optionClicked = Input().IsAnyPressed(kPauseSelectInputs);
#else
            const bool optionClicked = Input().IsAnyHeld(kPauseSelectInputs);
#endif
            if (optionClicked)
            {
                const auto option = static_cast<PauseOption>(field_124);
                switch (option)
                {
                    case PauseOption::eQuikSave:
                        // Confirm can share a button with a gameplay action. Keep the world paused
                        // until it is released, then snapshot before any gameplay objects update.
                        field_126_page = PauseMenuPages::eQuikSaveRelease;
                        break;
                    case PauseOption::eQuikLoad:
                        if (!QuikSave::HasManualSave())
                        {
                            break;
                        }
                        gQuicksave_SaveNextFrame = false;
                        gQuicksave_LoadNextFrame = true;
                        [[fallthrough]];
                    case PauseOption::eContinue:
                    {
                        field_11C = 0;
                        SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 40, 2400);
                        SND_Restart(mMap);
                        break;
                    }
                    case PauseOption::eSave:
                    {
                        if (Input().IsJoyStickEnabled() && ::Input().IsGamepadConnected())
                        {
                            const auto saves = SaveGame::ListNamedSaves(mResMan.mFs);
                            mGamepadSaveNames.clear();
                            // Keep the new-save choice first, even with an existing save list.
                            std::string newName;
                            for (std::size_t slot = 1;; ++slot)
                            {
                                newName = "Save " + std::to_string(slot);
                                const auto used = std::any_of(saves.begin(), saves.end(), [&](const NamedSave& save)
                                {
                                    return _strcmpi(newName.c_str(), save.mName.c_str()) == 0;
                                });
                                if (!used)
                                {
                                    break;
                                }
                            }
                            mGamepadSaveNames.push_back(std::move(newName));
                            for (const auto& save : saves)
                            {
                                mGamepadSaveNames.push_back(save.mName);
                            }
                            mGamepadSaveIndex = 0;
                            mConfirmOverwrite = false;
                            mNamedSaveFailed = false;
                            field_126_page = PauseMenuPages::eGamepadSave;
                            SfxPlayMono(relive::SoundEffects::IngameTransition, 90);
                            break;
                        }

                        field_126_page = PauseMenuPages::eSave_1;
                        mNamedSaveFailed = false;
                        field_12C = 0;
                        field_134 = 1;
                        SfxPlayMono(relive::SoundEffects::IngameTransition, 90);
                        s32 tmp = static_cast<s32>(MapWrapper::ToAO(mMap.mCurrentLevel));
                        if (mMap.mCurrentLevel == EReliveLevelIds::eRuptureFarmsReturn)
                        {
                            s16 row = 0;
                            auto pathId = SaveGame::GetPathId(mMap.mCurrentPath, &row);

                            if (pathId != -1)
                            {
                                tmp += row + 3;
                            }
                        }

                        auto curPathId = mMap.mCurrentPath;
                        char_type curPathIdNumBuf[12] = {};

                        strncpy(&saveNameBuffer_5080C6.characters[2], gLevelNames_4CE1D4[tmp], 19);
                        if (tmp != 12 && tmp != 14 && tmp != 15)
                        {
                            strcat(&saveNameBuffer_5080C6.characters[2], " ");
                            if (strlen(&saveNameBuffer_5080C6.characters[2]) < 18)
                            {
                                strcat(&saveNameBuffer_5080C6.characters[2], "p");
                            }
                            sprintf(curPathIdNumBuf, "%d", curPathId);
                            strncat(&saveNameBuffer_5080C6.characters[2], curPathIdNumBuf, 19u);
                        }

                        const char_type aux[2] = {18, 0};
                        strncat(&saveNameBuffer_5080C6.characters[2], aux, 19u);
#if ORIGINAL_PS1_BEHAVIOR // OG Change - Allow for exiting save menu using controller
                        ::Input().SetSaveMenuOpen(true); // Sets saveMenuOpen bool to true, instead of disabling input
#else
                        Input_DisableInput();
#endif
                        break;
                    }
                    case PauseOption::eControls:
                    {
                        field_126_page = PauseMenuPages::eControls_2;
                        field_128_controller_id = 0;
                        SfxPlayMono(relive::SoundEffects::IngameTransition, 90);
                        break;
                    }
                    case PauseOption::eRestartPath:
                    {
                        if (QuikSave::HasCheckpoint())
                        {
                            gQuicksave_SaveNextFrame = false;
                            gQuicksave_LoadNextFrame = false;
                            QuikSave::RestartPath(mMap);
                            field_11C = 0;
                            SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 40, 2400);
                            SND_Restart(mMap);
                        }
                        break;
                    }
                    case PauseOption::eQuit:
                    {
                        field_126_page = PauseMenuPages::eQuit_3;
                        field_124 = 0;
                        SfxPlayMono(relive::SoundEffects::IngameTransition, 90);
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            break;
        }
        case PauseMenuPages::eGamepadSave:
            UpdateGamepadSave();
            break;
        case PauseMenuPages::eNamedSaveRelease:
            if (!Input().IsAnyHeld(InputCommands::eUnPause_OrConfirm))
            {
                field_11C = 0;
                SND_Restart(mMap);
            }
            break;
        case PauseMenuPages::eSave_1:
        {
            if (field_12C)
            {
                if (field_12C == 4)
                {
                    if (field_134)
                    {
                        field_134 = 0;
                    }
                    else
                    {
                        auto* name = &saveNameBuffer_5080C6.characters[2];
                        if (SaveGame::SaveToFile(name))
                        {
                            mNamedSaveFailed = false;
                            field_12C = 5;
                        }
                        else
                        {
                            mNamedSaveFailed = true;
                            field_12C = 0;
                            const auto length = strlen(name);
                            name[length] = 18;
                            name[length + 1] = 0;
                            SfxPlayMono(relive::SoundEffects::ElectricZap, 0);
#if ORIGINAL_PS1_BEHAVIOR
                            ::Input().SetSaveMenuOpen(true);
#else
                            Input_DisableInput();
#endif
                        }
                    }
                }
                else if (field_12C == 5)
                {
                    field_11C = 0;
                    SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 40, 2400);
                    SND_Restart(mMap);
                }
                break;
            }

            auto last_pressed = static_cast<char_type>(Input_GetLastPressedKey());
            char_type lastPressedKeyNT[2] = {last_pressed, 0};

#if ORIGINAL_PS1_BEHAVIOR // OG Change - Exit save menu using controller
            if (last_pressed == VK_ESCAPE || last_pressed == VK_RETURN) // Keyboard ESC or ENTER
            {
                ::Input().SetSaveMenuOpen(false);
            }
            else if (Input().IsAnyPressed(InputCommands::eBack)) // Triangle
            {
                last_pressed = VK_ESCAPE;
                ::Input().SetSaveMenuOpen(false);
            }
            else if (Input().IsAnyPressed(InputCommands::eUnPause_OrConfirm)) // Cross or Start
            {
                last_pressed = VK_RETURN;
                ::Input().SetSaveMenuOpen(false);
            }
#endif

            if (!last_pressed)
            {
                break;
            }
            auto string_len_no_nullterminator = strlen(&saveNameBuffer_5080C6.characters[2]);
            switch (last_pressed)
            {
                case VK_ESCAPE:
                {
                    SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 40, 2400);
                    field_126_page = 0;
                    Input_Reset();
                    break;
                }
                case VK_RETURN:
                {
                    if (string_len_no_nullterminator <= 1)
                    {
                        SfxPlayMono(relive::SoundEffects::ElectricZap, 0);
                        break;
                    }
                    SfxPlayMono(relive::SoundEffects::IngameTransition, 90);
                    saveNameBuffer_5080C6.characters[string_len_no_nullterminator + 1] = 0;
                    field_12C = 4;
                    field_134 = 1;
                    Input_Reset();
                    break;
                }
                case VK_BACK:
                {
                    if (string_len_no_nullterminator <= 1)
                    {
                        SfxPlayMono(relive::SoundEffects::ElectricZap, 0);
                        break;
                    }
                    saveNameBuffer_5080C6.characters[string_len_no_nullterminator] = 18;
                    saveNameBuffer_5080C6.characters[string_len_no_nullterminator + 1] = 0;
                    SfxPlayMono(relive::SoundEffects::PickupItem, 0);
                    break;
                }
                default:
                {
                    if (strspn(lastPressedKeyNT, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 !-"))
                    {
                        if (lastPressedKeyNT[0] != 32 || (string_len_no_nullterminator != 1 && saveNameBuffer_5080C6.characters[string_len_no_nullterminator] != lastPressedKeyNT[0]))
                        {
                            if (string_len_no_nullterminator > 19)
                            {
                                SfxPlayMono(relive::SoundEffects::SackWobble, 0);
                            }
                            else
                            {
                                saveNameBuffer_5080C6.characters[string_len_no_nullterminator + 1] = lastPressedKeyNT[0];
                                saveNameBuffer_5080C6.characters[string_len_no_nullterminator + 2] = 18;
                                saveNameBuffer_5080C6.characters[string_len_no_nullterminator + 3] = 0;
                                SfxPlayMono(relive::SoundEffects::RockBounce, 0);
                            }
                        }
                        else
                        {
                            SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 30, 2600);
                        }
                    }
                    else
                    {
                        SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 70, 2200);
                    }
                    break;
                }
            }
            break;
        }
        case PauseMenuPages::eControls_2:
        {
            if (Input().IsAnyPressed(InputCommands::eBack | InputCommands::eHop))
            {
                field_126_page = 0;
                SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 40, 2400);
            }

            if (Input().IsAnyPressed(
                    InputCommands::eThrowItem | InputCommands::eUnPause_OrConfirm | InputCommands::eDoAction | InputCommands::eCheatMode | InputCommands::eUp | InputCommands::eRight | InputCommands::eDown | InputCommands::eLeft))
            {
                field_128_controller_id++;
                if (field_128_controller_id < 2)
                {
                    SfxPlayMono(relive::SoundEffects::IngameTransition, 90);
                }
                else
                {
                    field_128_controller_id = 0;
                    field_126_page = PauseMenuPages::ePause_0;
                    SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 40, 2400);
                }
            }
            break;
        }
        case PauseMenuPages::eQuikSaveRelease:
        {
            if (!Input().IsAnyHeld(kPauseSelectInputs))
            {
                gQuicksave_LoadNextFrame = false;
                gQuicksave_SaveNextFrame = !QuikSave::CanUseQuikSave(mMap);
                if (!gQuicksave_SaveNextFrame)
                {
                    QuikSave::DoQuicksave(mMap);
                }
                field_11C = 0;
                SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 40, 2400);
                SND_Restart(mMap);
            }
            break;
        }
        case PauseMenuPages::eQuit_3:
        {
            if (Input().IsAnyPressed(InputCommands::eBack | InputCommands::eHop))
            {
                field_126_page = 0;
                SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 40, 2400);
            }

            if (Input().IsAnyPressed(InputCommands::eThrowItem | InputCommands::eUnPause_OrConfirm | InputCommands::eDoAction))
            {
                if (auto* controller = mResMan.ControllerRecording())
                {
                    controller->Discard("quit_to_menu");
                }
                field_11C = 0;
                SFX_Play_Pitch(relive::SoundEffects::PossessEffect, 40, 2400);
                if (gPauseMenu && gPauseMenu == this)
                {
                    gPauseMenu->SetDead(true);
                }
                else
                {
                    SetDead(true);
                }
                gPauseMenu = nullptr;
                mMap.SetActiveCam(EReliveLevelIds::eMenu, 1, CameraIds::Menu::eMainMenu_1, CameraSwapEffects::eInstantChange_0, {}, 0);
                mMap.mFreeAllAnimAndPalts = true;
                Input().SetCurrentController(InputObject::PadIndex::First);
            }
            break;
        }
        default:
        {
            break;
        }
    }

    if (!field_11C)
    {
        Input().Update(GetGameAutoPlayer());
        SetDrawable(false);
        gDisableFontFlicker = false;
        return ModalState::eFinished;
    }
    return ModalState::eRunning;
}

static constexpr PauseMenu::PauseEntry kPauseEntries[] = {
    {184, 64, "CONTINUE", 128u, 16u, 255u, '\x01'},
    {184, 84, "QUIKSAVE", 128u, 16u, 255u, '\x01'},
    {184, 104, "QUIKLOAD", 128u, 16u, 255u, '\x01'},
    {184, 124, "SAVE", 128u, 16u, 255u, '\x01'},
    {184, 144, "CONTROLS", 128u, 16u, 255u, '\x01'},
    {184, 164, "RESTART PATH", 128u, 16u, 255u, 1},
    {184, 184, "QUIT", 128u, 16u, 255u, '\x01'},
    {184, 42, "- paused -", 228u, 116u, 99u, '\x01'},
    {0, 0, nullptr, 0u, 0u, 0u, '\0'}};

PauseMenu::PauseEntry PauseEntry2_4CDE98[2] = {
    {184, 205, "r1p01c01", 128u, 16u, 255u, '\x01'},
    {0, 0, nullptr, 0u, 0u, 0u, '\0'}};

PauseMenu::PauseEntry quitEntries_4CDEA8[3] = {
    {184, 110, "REALLY QUIT?", 128u, 16u, 255u, '\x01'},
    {184, 135, kAO_ConfirmContinue " yes   " kAO_Esc " no", 160u, 160u, 160u, '\x01'},
    {0, 0, nullptr, 0u, 0u, 0u, '\0'}};

PauseMenu::PauseEntry controlsPageOne_4CDF00[17] = {
    {184, 205, kAO_ConfirmContinue " more  " kAO_Esc " exit", 128u, 16u, 255u, '\x01'},
    {184, 20, "Actions", 127u, 127u, 127u, '\x01'},
    {80, 50, kAO_Run " + " kAO_Left " " kAO_Right, 160u, 160u, 160u, '\0'},
    {80, 70, kAO_Sneak " + " kAO_Left " " kAO_Right, 160u, 160u, 160u, '\0'},
    {80, 90, kAO_Jump_Or_Hello " " kAO_Or " " kAO_Up, 160u, 160u, 160u, '\0'},
    {80, 110, kAO_Crouch " " kAO_Or " " kAO_Down, 160u, 160u, 160u, '\0'},
    {80, 130, kAO_Throw " + " kAO_DirectionalButtons, 160u, 160u, 160u, '\0'},
    {80, 150, kAO_Action, 160u, 160u, 160u, '\0'},
    {80, 170, kAO_Up, 160u, 160u, 160u, '\0'},
    {200, 50, "run", 128u, 16u, 255u, '\0'},
    {200, 70, "sneak", 128u, 16u, 255u, '\0'},
    {200, 90, "jump", 128u, 16u, 255u, '\0'},
    {200, 110, "crouch", 128u, 16u, 255u, '\0'},
    {200, 130, "throw", 128u, 16u, 255u, '\0'},
    {200, 150, "action", 128u, 16u, 255u, '\0'},
    {200, 170, "mount " kAO_Or " zturn", 128u, 16u, 255u, '\0'},
    {0, 0, nullptr, 0u, 0u, 0u, '\0'}};

PauseMenu::PauseEntry gamepadGameSpeak_4CDFD0[21] = {
    {184, 205, kAO_Esc " exit", 128u, 16u, 255u, '\x01'},
    {184, 20, "GameSpeak", 127u, 127u, 127u, '\x01'},
    {184, 55, kAO_Speak1 " + " kAO_Speak2, 160u, 160u, 160u, '\x01'},
    {184, 75, "chant", 128u, 16u, 255u, '\x01'},
    {100, 104, "hello", 128u, 16u, 255u, '\0'},
    {100, 126, "angry", 128u, 16u, 255u, '\0'},
    {100, 148, "wait", 128u, 16u, 255u, '\0'},
    {100, 170, "follow me", 128u, 16u, 255u, '\0'},
    {290, 104, "whistle ", 128u, 16u, 255u, '\0'},
    {290, 126, "fart", 128u, 16u, 255u, '\0'},
    {290, 148, "whistle ", 128u, 16u, 255u, '\0'},
    {290, 170, "laugh", 128u, 16u, 255u, '\0'},
    {2, 104, kAO_Speak1 "+" kAO_Jump_Or_Hello, 160u, 160u, 160u, '\0'},
    {2, 126, kAO_Speak1 "+" kAO_Throw, 160u, 160u, 160u, '\0'},
    {2, 148, kAO_Speak1 "+" kAO_Crouch, 160u, 160u, 160u, '\0'},
    {2, 170, kAO_Speak1 "+" kAO_Action, 160u, 160u, 160u, '\0'},
    {192, 104, kAO_Speak2 "+" kAO_Jump_Or_Hello, 160u, 160u, 160u, '\0'},
    {192, 126, kAO_Speak2 "+" kAO_Throw, 160u, 160u, 160u, '\0'},
    {192, 148, kAO_Speak2 "+" kAO_Crouch, 160u, 160u, 160u, '\0'},
    {192, 170, kAO_Speak2 "+" kAO_Action, 160u, 160u, 160u, '\0'},
    {0, 0, nullptr, 0u, 0u, 0u, '\0'}};

PauseMenu::PauseEntry keyboardGameSpeak_4CE0D0[21] = {
    {184, 205, kAO_Esc " exit", 128u, 16u, 255u, '\x01'},
    {184, 20, "GameSpeak", 127u, 127u, 127u, '\x01'},
    {184, 55, "0", 160u, 160u, 160u, '\x01'},
    {184, 75, "chant", 128u, 16u, 255u, '\x01'},
    {90, 104, "hello", 128u, 16u, 255u, '\0'},
    {90, 126, "follow me", 128u, 16u, 255u, '\0'},
    {90, 148, "wait", 128u, 16u, 255u, '\0'},
    {90, 170, "angry", 128u, 16u, 255u, '\0'},
    {240, 104, "laugh", 128u, 16u, 255u, '\0'},
    {240, 126, "whistle ", 128u, 16u, 255u, '\0'},
    {240, 148, "fart", 128u, 16u, 255u, '\0'},
    {240, 170, "whistle ", 128u, 16u, 255u, '\0'},
    {52, 104, "1", 160u, 160u, 160u, '\0'},
    {52, 126, "2", 160u, 160u, 160u, '\0'},
    {52, 148, "3", 160u, 160u, 160u, '\0'},
    {52, 170, "4", 160u, 160u, 160u, '\0'},
    {202, 104, "5", 160u, 160u, 160u, '\0'},
    {202, 126, "6", 160u, 160u, 160u, '\0'},
    {202, 148, "7", 160u, 160u, 160u, '\0'},
    {202, 170, "8", 160u, 160u, 160u, '\0'},
    {0, 0, nullptr, 0u, 0u, 0u, '\0'}};

void PauseMenu::DrawEntries(OrderingTable& ot, const PauseEntry* entry, s16 selectedEntryId, s32 polyOffset = 0)
{
    for (s16 entryId = 0; entry[entryId].field_4_strBuf; ++entryId)
    {
        s16 colourOffset;
        if (entryId == selectedEntryId && field_126_page != 1)
        {
            colourOffset = field_11E_selected_glow;
        }
        else
        {
            colourOffset = 0;
        }
        char_type formattedString[128] = {};
        String_FormatString(entry[entryId].field_4_strBuf, formattedString);
        s16 clampedFontWidth;
        if (entry[entryId].field_B == 1)
        {
            s16 font_width_2 = static_cast<s16>(field_E4_font.MeasureTextWidth(formattedString));
            clampedFontWidth = font_width_2 >= 608 ? 16 : (entry[entryId].x - font_width_2 / 2);
        }
        else
        {
            clampedFontWidth = entry[entryId].x;
        }
        const bool disabled = entry == kPauseEntries && !PauseOptionEnabled(static_cast<PauseOption>(entryId), mResMan.AllowsOddyseeManualQuikSave());
        polyOffset = field_E4_font.DrawString(
            ot,
            formattedString,
            clampedFontWidth,
            entry[entryId].y,
            relive::TBlendModes::eBlend_0,
            1,
            0,
            Layer::eLayer_Menu_41,
            disabled ? 80u : static_cast<u8>(colourOffset + entry[entryId].mRed),
            disabled ? 80u : static_cast<u8>(colourOffset + entry[entryId].mGreen),
            disabled ? 80u : static_cast<u8>(colourOffset + entry[entryId].mBlue),
            polyOffset,
            FP_FromInteger(1),
            640,
            0);
    }

    const u8 color = (field_126_page == PauseMenuPages::ePause_0 || field_126_page == PauseMenuPages::eQuikSaveRelease) ? 160 : 100;
    Poly_G4* pPrim = &field_158;
    pPrim->SetRGB0(color, color, color);
    pPrim->SetRGB1(color, color, color);
    pPrim->SetRGB2(color, color, color);
    pPrim->SetXY0(0, 0);
    pPrim->SetXY1(640, 0);
    pPrim->SetXY2(0, 240);
    pPrim->SetXY3(640, 240);
    pPrim->SetBlendMode(relive::TBlendModes::eBlend_2);
    pPrim->SetSemiTransparent(true);
    pPrim->SetShadeTex(false);
    ot.Add(Layer::eLayer_Menu_41, pPrim);
}

void PauseMenu::RenderGamepadSave(OrderingTable& ot)
{
    const bool saved = field_126_page == PauseMenuPages::eNamedSaveRelease;
    const char* title = mGamepadSaveIndex == 0 ? "Create new save" : "Overwrite existing save";
    if (mConfirmOverwrite)
    {
        title = "Confirm overwrite?";
    }
    if (saved)
    {
        title = "Game saved";
    }

    const PauseEntry entries[] = {
        {184, 62, title, 160, 160, 160, 1},
        {184, 106, mGamepadSaveNames[mGamepadSaveIndex].c_str(), 128, 16, 255, 1},
        {184, 136, mNamedSaveFailed ? "Could not save game" : " ", 255, 104, 104, 1},
        {184, 162, mConfirmOverwrite || saved ? " " : kAO_Left " " kAO_Right " choose save", 160, 160, 160, 1},
        {184, 192, saved ? " " : kAO_ConfirmContinue " save   " kAO_Esc " back", 160, 160, 160, 1},
        {},
    };
    DrawEntries(ot, entries, -1);
}

void PauseMenu::RenderRecordingIndicator(OrderingTable& ot)
{
    constexpr auto layer = Layer::eLayer_Menu_41;
    const bool oldScreenSpace = gFontDrawScreenSpace;
    gFontDrawScreenSpace = true;
    mRecordingFont.DrawString(ot, "REC PAUSED", 498, 16, relive::TBlendModes::eBlend_0,
        0, 0, layer, 255, 225, 211, 0, FP_FromDouble(0.75), 640, 0);
    gFontDrawScreenSpace = oldScreenSpace;

    if (((SYS_GetTicks() - mRecordingPauseTicks) / 500) % 2 == 0)
    {
        // Three horizontal bands form a small red dot in screen space.
        constexpr s16 widths[] = {5, 9, 5};
        constexpr s16 tops[] = {19, 21, 26};
        constexpr s16 heights[] = {2, 5, 2};
        for (std::size_t i = 0; i < mRecordingDot.size(); ++i)
        {
            auto& dot = mRecordingDot[i];
            const s16 x = 484 - widths[i] / 2;
            dot.SetXY0(x, tops[i]);
            dot.SetXY1(x + widths[i], tops[i]);
            dot.SetXY2(x, tops[i] + heights[i]);
            dot.SetXY3(x + widths[i], tops[i] + heights[i]);
            dot.SetRGB0(255, 30, 30);
            dot.SetRGB1(255, 30, 30);
            dot.SetRGB2(255, 30, 30);
            dot.SetRGB3(255, 30, 30);
            ot.Add(layer, &dot);
        }
    }
}

void PauseMenu::VRender(OrderingTable& ot)
{
    if (const auto* controller = mResMan.ControllerRecording(); controller && controller->IsRecording())
    {
        RenderRecordingIndicator(ot);
    }
    switch (field_126_page)
    {
        case PauseMenuPages::ePause_0:
        case PauseMenuPages::eQuikSaveRelease:
        case PauseMenuPages::eQuit_3:
        {
            const PauseEntry* entries = &quitEntries_4CDEA8[0];
            if (field_126_page != PauseMenuPages::eQuit_3)
            {
                entries = kPauseEntries;
            }
            char_type cameraNameBuffer[48] = {};
            Path_Format_CameraName(
                cameraNameBuffer,
                mMap.mCurrentLevel,
                mMap.mCurrentPath,
                mMap.mCurrentCamera);
            cameraNameBuffer[8] = 0;
            if (strlen(cameraNameBuffer) != 0)
            {
                for (unsigned idx = 0; idx < strlen(cameraNameBuffer); idx++)
                {
                    s8 letter = cameraNameBuffer[idx];
                    s8 letterCandidate = 0;
                    if (letter < 'A' || letter > 'Z')
                    {
                        if (letter < '0' || letter > '9')
                        {
                            continue;
                        }
                        letterCandidate = letter - 26;
                    }
                    else
                    {
                        letterCandidate = letter | ' ';
                    }
                    cameraNameBuffer[idx] = letterCandidate;
                }
            }
            auto polyOffset = field_E4_font.DrawString(
                ot,
                cameraNameBuffer,
                static_cast<s16>(PauseEntry2_4CDE98[0].x - field_E4_font.MeasureTextWidth(cameraNameBuffer) / 2),
                PauseEntry2_4CDE98[0].y,
                relive::TBlendModes::eBlend_0,
                1,
                0,
                Layer::eLayer_Menu_41,
                128,
                16,
                255,
                0,
                FP_FromInteger(1),
                640,
                0);
            if (entries == kPauseEntries && mResMan.GetOddyseeModPreferences().mMudokonRescueTracker)
            {
                const auto& tracker = static_cast<const Map&>(mMap).GetRescueProgress();
                const auto progress = tracker.Query(mMap.mCurrentLevel, mMap.mCurrentPath);
                const bool hasAreaIcons = progress.mSaved || progress.mDead || progress.mRemaining;
                if (progress.mComplete && (hasAreaIcons || tracker.GetSnapshot().mIncompleteAreas.empty()))
                {
                    mRescueTracker.Render(ot, progress);
                }
                else
                {
                    const s32 total = Path_GetTotalMuds(mMap.mCurrentLevel, mMap.mCurrentPath);
                    const s32 remaining = std::max<s32>(0, total - gRescuedMudokons - gKilledMudokons);
                    char message[96];
                    std::snprintf(message, sizeof(message), "Campaign: %d saved, %d dead, %d remaining",
                                  gRescuedMudokons, gKilledMudokons, remaining);
                    const auto scale = FP_FromDouble(0.65);
                    const auto width = field_E4_font.MeasureScaledTextWidth(message, scale);
                    polyOffset = field_E4_font.DrawString(
                        ot, message, 184 - width / 2, 225, relive::TBlendModes::eBlend_0,
                        0, 0, Layer::eLayer_Menu_41, 224, 211, 184, polyOffset, scale, 640, 0);
                }
            }
            DrawEntries(ot, entries, field_124, polyOffset);
            break;
        }
        case PauseMenuPages::eGamepadSave:
        case PauseMenuPages::eNamedSaveRelease:
            RenderGamepadSave(ot);
            break;
        case PauseMenuPages::eSave_1:
        {
            const PauseEntry entries[] = {
                {184, 120, &saveNameBuffer_5080C6.characters[2], 128, 16, 255, 1},
                {184, 150, mNamedSaveFailed ? "Could not save game" : " ", 255, 104, 104, 1},
                {184, 180, "enter   save", 160, 160, 160, 1},
                {184, 205, "esc   cancel", 160, 160, 160, 1},
                {},
            };
            DrawEntries(ot, entries, -1);
            break;
        }
        case PauseMenuPages::eControls_2:
        {
            PauseEntry* entries = nullptr;
            if (field_128_controller_id == 1)
            {
                if (Input().IsJoyStickEnabled())
                {
                    entries = &gamepadGameSpeak_4CDFD0[0];
                }
                else
                {
                    entries = &keyboardGameSpeak_4CE0D0[0];
                }
            }
            else
            {
                entries = &controlsPageOne_4CDF00[0] + field_128_controller_id;
            }
            DrawEntries(ot, entries, 0);
            break;
        }
        default:
        {
            ALIVE_FATAL("Unknown menu page!");
        }
    }
}

} // namespace AO
