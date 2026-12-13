#include "stdafx.h"
#include "Input.hpp"
#include "../relive_lib/logger.hpp"
#include "../relive_lib/Function.hpp"
#include "Engine.hpp"
#include "../relive_lib/Sys.hpp"
#include "../relive_lib/Sound/Sound.hpp"
#include "../relive_lib/Events.hpp"
#include "PsxRender.hpp"
#include "GameAutoPlayer.hpp"
#include "../relive_lib/IniFile.hpp"
#include "../relive_lib/ResourceManagerWrapper.hpp"
#include <sstream>
#include <algorithm>
#include <SDL3/SDL_gamepad.h>
#include <FatalError.hpp>
#include <nlohmann/json.hpp>

static nlohmann::json sDemoData;
static SDL_Gamepad* pSDLController = nullptr;
static bool sGamepadRumbleEnabled = true;
static bool sGamepadRumbleActive = false;
static f32 sGamepadVibration = 0.0f;

static void StopGamepadRumble()
{
    if (sGamepadRumbleActive && pSDLController && SDL_GamepadConnected(pSDLController))
    {
        SDL_RumbleGamepad(pSDLController, 0, 0, 0);
    }
    sGamepadRumbleActive = false;
    sGamepadVibration = 0.0f;
}

// Bitmask for all menu-exclusive (navigation, entering, etc.) input commands
const u32 AllMenuCommandsMask = (InputCommands::ePause | InputCommands::eUnPause_OrConfirm | InputCommands::eBack | InputCommands::eConfigure);

// Is a joystick plugged in and can be switched to?
bool sJoystickAvailable = false;

// Is the joystick selected as the active controller device (instead of keyboard)?
bool sJoystickEnabled = false;

s32 sJoystickNumButtons_5C2EFC = 0;
s32 sJoystickID_5C2F00 = 0;
s32 sJoystickCapFlags_5C2EDC = 0;
bool sJoyStateIsInit_5C2EE0 = 0;
s32 sJoyLastTick_5C2EEC = 0;
s32 sGamepadCapFlags_5C2EF8 = 0;


u8 sInputKeyStates_BD2F60[256] = {};
u8 sInputEnabled_BBB9D0 = 0;
InputObject sInputObject = {};
u16 sCurrentControllerIndex = 0;
s16 bLongerTimeoutToNextDemo = 0;
u32 sLastPressedKey = 0;
s32 sIsAKeyDown = 0;
s8 sAllowedGameKeys_5C9D30[256] = {};
const char_type* sKeyNames_5C9394[256] = {};
const char_type* sJoyButtonNames_5C9908[10] = {};
u32 sKeyboardBindings_5C9930[256] = {};
s32 sGamePadBindings_5C98E0[10] = {};
t_InputCallback sInputCallbackFunc_BD1870 = 0;

char_type sGamePadStr_555708[32] = {"Game Pad"};
char_type sGamePadStr_55E85C[32] = {"Game Pad"};

s32 bAbsX_5C2EE8 = 0;
s32 bAbsY_5C2EA4 = 0;
s32 bAutoX_5C2EE4 = 0;
s32 bAutoY_5C2EF0 = 0;

u32 sLastPad_Input_BD1878 = 0;
bool sReadPadEnable_BD1874 = false;

InputBinding sDefaultKeyboardBindings_55EAD8[36] = {
    {VK_LEFT, InputCommands::eLeft},
    {VK_RIGHT, InputCommands::eRight},
    {VK_UP, InputCommands::eUp},
    {VK_DOWN, InputCommands::eDown},
    {VK_CONTROL, InputCommands::eDoAction},
    {VK_MENU, InputCommands::eSneak},
    {VK_SHIFT, InputCommands::eRun},
    {VK_SPACE, InputCommands::eHop},
    {'Z', InputCommands::eThrowItem},
    {'X', static_cast<InputCommands>(InputCommands::eUnPause_OrConfirm | InputCommands::eFartOrRoll)},
    {VK_ESCAPE, static_cast<InputCommands>(InputCommands::ePause | InputCommands::eBack)},
    {VK_RETURN, static_cast<InputCommands>(InputCommands::eUnPause_OrConfirm | InputCommands::eFartOrRoll)},
    {VK_TAB, InputCommands::eCheatMode},
    {'1', InputCommands::eGameSpeak1},
    {'2', InputCommands::eGameSpeak2},
    {'3', InputCommands::eGameSpeak3},
    {'4', InputCommands::eGameSpeak4},
    {'5', InputCommands::eGameSpeak5},
    {'6', InputCommands::eGameSpeak6},
    {'7', InputCommands::eGameSpeak7},
    {'8', InputCommands::eGameSpeak8},
    {'0', InputCommands::eChant},
    {VK_NUMPAD1, InputCommands::eGameSpeak1},
    {VK_NUMPAD2, InputCommands::eGameSpeak2},
    {VK_NUMPAD3, InputCommands::eGameSpeak3},
    {VK_NUMPAD4, InputCommands::eGameSpeak4},
    {VK_NUMPAD5, InputCommands::eGameSpeak5},
    {VK_NUMPAD6, InputCommands::eGameSpeak6},
    {VK_NUMPAD7, InputCommands::eGameSpeak7},
    {VK_NUMPAD8, InputCommands::eGameSpeak8},
    {VK_NUMPAD0, InputCommands::eChant},
    {'C', InputCommands::eConfigure},
    {VK_PRIOR, static_cast<InputCommands>(0x20000000)},
    {VK_NEXT, static_cast<InputCommands>(0x40000000)},
    {VK_DELETE, static_cast<InputCommands>(0x10000000)},
    {0, static_cast<InputCommands>(0)}};

constexpr s32 kGamepadWestButtonIndex = 0;

const u32 sDefaultGamepadBindings_55EA2C[10] = {
    InputCommands::eDoAction,                                             // Square / X
    InputCommands::eFartOrRoll | InputCommands::eUnPause_OrConfirm, // Cross / A
    InputCommands::eThrowItem,                                            // Circle / B
    InputCommands::eHop | InputCommands::eBack,                     // Triangle / Y
    InputCommands::eLeftGameSpeak,                                               // L1 / LB
    InputCommands::eRun,                                                  // R1 / RB
    InputCommands::eRightGameSpeak,                                               // L2 / LT
    InputCommands::eSneak,                                                // R2 / RT
    0,
    InputCommands::ePause | InputCommands::eUnPause_OrConfirm // Start / Menu
};

// For joysticks with very little buttons, depending on strength of joystick, will make abe
// automatically run/sneak.
void Input_StickControl_45FF60(f32 x, f32 y, u32* buttons)
{
    if (!bAutoX_5C2EE4 && !bAutoY_5C2EF0)
    {
        return;
    }

    if (bAutoX_5C2EE4)
    {
        if (bAbsX_5C2EE8)
        {
            x = -x;
        }

        if (bAutoX_5C2EE4 == 1)
        {
            if (x > 0.3f)
            {
                *buttons |= InputCommands::eRun;
            }
        }
        else if (bAutoX_5C2EE4 == 2)
        {
            if (x > 0.15f)
            {
                *buttons |= InputCommands::eSneak;
            }

            if (x < -0.25f)
            {
                *buttons |= InputCommands::eRun;
            }
        }
    }

    if (bAutoY_5C2EF0)
    {
        if (bAbsY_5C2EA4)
        {
            y = -y;
        }

        if (bAutoY_5C2EF0 == 1)
        {
            if (y > 0.3f)
            {
                *buttons |= InputCommands::eDoAction;
            }
        }
        else if (bAutoY_5C2EF0 == 2)
        {
            if (y > 0.15f)
            {
                *buttons |= InputCommands::eThrowItem;
            }

            if (y < -0.25f)
            {
                *buttons |= InputCommands::eDoAction;
            }
        }
    }
}

void Input_GetJoyState_SDL(f32* pX1, f32* pY1, f32* pX2, f32* pY2, u32* pButtons)
{
    f32 deadzone = 0.2f;

    *pButtons = 0;
    *pX1 = 0;
    *pY1 = 0;
    *pX2 = 0;
    *pY2 = 0;

    if (pSDLController != nullptr)
    {
        sJoystickNumButtons_5C2EFC = SDL_GetNumJoystickButtons(SDL_GetGamepadJoystick(pSDLController));
        sGamepadCapFlags_5C2EF8 = 0xFFFF;

        f32 f_LX = SDL_GetGamepadAxis(pSDLController, SDL_GAMEPAD_AXIS_LEFTX) / 32767.0f;
        f32 f_LY = SDL_GetGamepadAxis(pSDLController, SDL_GAMEPAD_AXIS_LEFTY) / 32767.0f;

        f32 f_RX = SDL_GetGamepadAxis(pSDLController, SDL_GAMEPAD_AXIS_RIGHTX) / 32767.0f;
        f32 f_RY = SDL_GetGamepadAxis(pSDLController, SDL_GAMEPAD_AXIS_RIGHTY) / 32767.0f;

        // Joysticks
        if (abs(f_LX) > deadzone)
            *pX1 = f_LX;
        if (abs(f_LY) > deadzone)
            *pY1 = f_LY;

        if (abs(f_RX) > deadzone)
            *pX2 = f_RX;
        if (abs(f_RY) > deadzone)
            *pY2 = f_RY;

        // DPad Movement
        if (SDL_GetGamepadButton(pSDLController, SDL_GAMEPAD_BUTTON_DPAD_RIGHT))
            *pX1 = 1;
        else if (SDL_GetGamepadButton(pSDLController, SDL_GAMEPAD_BUTTON_DPAD_LEFT))
            *pX1 = -1;
        if (SDL_GetGamepadButton(pSDLController, SDL_GAMEPAD_BUTTON_DPAD_UP))
            *pY1 = -1;
        else if (SDL_GetGamepadButton(pSDLController, SDL_GAMEPAD_BUTTON_DPAD_DOWN))
            *pY1 = 1;


    #define M_SDLGAMEPAD_BIND(BIT, PAD_BUTTON)                                \
        {                                                                     \
            if (SDL_GetGamepadButton(pSDLController, PAD_BUTTON) == 1) \
            {                                                                 \
                *pButtons |= (1 << BIT);                                      \
            }                                                                 \
        }


        M_SDLGAMEPAD_BIND(kGamepadWestButtonIndex, SDL_GAMEPAD_BUTTON_WEST);
        M_SDLGAMEPAD_BIND(1, SDL_GAMEPAD_BUTTON_SOUTH);
        M_SDLGAMEPAD_BIND(2, SDL_GAMEPAD_BUTTON_EAST);
        M_SDLGAMEPAD_BIND(3, SDL_GAMEPAD_BUTTON_NORTH);
        M_SDLGAMEPAD_BIND(4, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
        M_SDLGAMEPAD_BIND(5, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
        M_SDLGAMEPAD_BIND(8, SDL_GAMEPAD_BUTTON_BACK);
        M_SDLGAMEPAD_BIND(9, SDL_GAMEPAD_BUTTON_START);

        if (SDL_GetGamepadAxis(pSDLController, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 32)
            *pButtons |= (1 << 6);
        if (SDL_GetGamepadAxis(pSDLController, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 32)
            *pButtons |= (1 << 7);

        // 0 Square
        // 1 Cross
        // 2 Circle
        // 3 Triangle
        // 4 L1
        // 5 R1
        // 6 L2
        // 7 R2
        // 8 Back
        // 9 Start

        if (sGamepadRumbleEnabled
            && SDL_GetBooleanProperty(SDL_GetGamepadProperties(pSDLController), SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN, false))
        {
            const s32 screenShake = std::max(abs(gScreenXOffset), abs(gScreenYOffset));
            if (screenShake > 0)
            {
                sGamepadVibration = std::min(screenShake, 30) / 30.0f;
            }
            else if (EventGet(Event::kEventScreenShake))
            {
                sGamepadVibration = 1.0f;
            }

            const u16 amount = static_cast<u16>(sGamepadVibration * 0xFFFF);
            if (amount > 0)
            {
                sGamepadRumbleActive = SDL_RumbleGamepad(pSDLController, amount, amount, 200);
                sGamepadVibration = std::max(0.0f, sGamepadVibration - 0.2f);
            }
            else if (sGamepadRumbleActive)
            {
                StopGamepadRumble();
            }
        }
    }
}

void Input_GetJoyState_460280(f32* pX1, f32* pY1, f32* pX2, f32* pY2, u32* pButtons)
{
    Input_GetJoyState_SDL(pX1, pY1, pX2, pY2, pButtons);
}

u8 Input_GetInputEnabled_4EDDE0()
{
    return sInputEnabled_BBB9D0 != 0;
}

s8 Input_GetKeyState_4EDD20(s32 key)
{
    const s8 keyState = sInputKeyStates_BD2F60[key] & 0x80;
    sInputKeyStates_BD2F60[key] = keyState;
    return keyState;
}

void Input_EnableInput_4EDDD0()
{
    sInputEnabled_BBB9D0 = true;
}

void Input_DisableInputForPauseMenuAndDebug_4EDDC0()
{
    sInputEnabled_BBB9D0 = false;
}

struct KeyName final
{
    char_type field_0_name[10];
};

struct KeyNames final
{
    KeyName keys[32];
};

KeyNames sKeyboardDisplayKeyNames_5C9E30 = {};
KeyNames sGamepadDisplayKeyNames_5C9798 = {};

void Input_Init_Names_491870()
{
    sKeyboardDisplayKeyNames_5C9E30 = {};

    strcpy(sKeyboardDisplayKeyNames_5C9E30.keys[0].field_0_name, kAllYa);
    strcpy(sKeyboardDisplayKeyNames_5C9E30.keys[1].field_0_name, kSorry);
    strcpy(sKeyboardDisplayKeyNames_5C9E30.keys[2].field_0_name, kStopIt);
    strcpy(sKeyboardDisplayKeyNames_5C9E30.keys[3].field_0_name, kChant);

    u32 bindingMask = 16;
    for (s32 i = 4; i < 32; i++)
    {
        char_type* keyNamePtr = sKeyboardDisplayKeyNames_5C9E30.keys[i].field_0_name;
        for (s32 keyNameIdx = 0; keyNameIdx < 256; keyNameIdx++)
        {
            if (bindingMask & sKeyboardBindings_5C9930[keyNameIdx])
            {
                strcpy(keyNamePtr, sKeyNames_5C9394[keyNameIdx]);
            }
        }

        bindingMask <<= 1;
    }

    s32 eSpeak1idx = -1;
    s32 eSpeak2idx = -1;

    sGamepadDisplayKeyNames_5C9798 = {};

    for (s32 i = 0; i < 10; i++)
    {
        if (sGamePadBindings_5C98E0[i] & InputCommands::eLeftGameSpeak)
        {
            sprintf(sGamepadDisplayKeyNames_5C9798.keys[10].field_0_name, "%s+%s", sJoyButtonNames_5C9908[i], sJoyButtonNames_5C9908[3]);
            sprintf(sGamepadDisplayKeyNames_5C9798.keys[11].field_0_name, "%s+%s", sJoyButtonNames_5C9908[i], sJoyButtonNames_5C9908[0]);
            sprintf(sGamepadDisplayKeyNames_5C9798.keys[12].field_0_name, "%s+%s", sJoyButtonNames_5C9908[i], sJoyButtonNames_5C9908[1]);
            sprintf(sGamepadDisplayKeyNames_5C9798.keys[13].field_0_name, "%s+%s", sJoyButtonNames_5C9908[i], sJoyButtonNames_5C9908[2]);
            eSpeak1idx = i;
        }
        else if (sGamePadBindings_5C98E0[i] & InputCommands::eRightGameSpeak)
        {
            sprintf(sGamepadDisplayKeyNames_5C9798.keys[14].field_0_name, "%s+%s", sJoyButtonNames_5C9908[i], sJoyButtonNames_5C9908[1]);
            sprintf(sGamepadDisplayKeyNames_5C9798.keys[15].field_0_name, "%s+%s", sJoyButtonNames_5C9908[i], sJoyButtonNames_5C9908[3]);
            sprintf(sGamepadDisplayKeyNames_5C9798.keys[16].field_0_name, "%s+%s", sJoyButtonNames_5C9908[i], sJoyButtonNames_5C9908[2]);
            sprintf(sGamepadDisplayKeyNames_5C9798.keys[17].field_0_name, "%s+%s", sJoyButtonNames_5C9908[i], sJoyButtonNames_5C9908[0]);
            eSpeak2idx = i;
        }

        if (sGamePadBindings_5C98E0[i])
        {
            s32 curBinding = sGamePadBindings_5C98E0[i];
            for (s32 k = 0; k < 32; k++)
            {
                if (curBinding & 1)
                {
                    strcpy(sGamepadDisplayKeyNames_5C9798.keys[k].field_0_name, sJoyButtonNames_5C9908[i]);
                }
                curBinding >>= 1;
                if (!curBinding)
                {
                    break;
                }
            }
        }
    }

    if (eSpeak1idx != -1 && eSpeak2idx != -1)
    {
        sprintf(sGamepadDisplayKeyNames_5C9798.keys[18].field_0_name, "%s+%s", sJoyButtonNames_5C9908[eSpeak1idx], sJoyButtonNames_5C9908[eSpeak2idx]);
    }

    // NOTE: diversion from OG!
    // adding the UnPause_OrConfirm command's own gamepad button string (AE does not use it in menus, but AO does)
    strcpy(sGamepadDisplayKeyNames_5C9798.keys[20].field_0_name, sJoyButtonNames_5C9908[1]);
}

const char_type* Input_GetButtonString_492530(const char_type* idx, s32 controllerType)
{
    const char_type* ret = ""; // don't crash the game if the buttonstring cannot be looked up
    if (controllerType == 0)
    {
        ret = sKeyboardDisplayKeyNames_5C9E30.keys[*idx - 1].field_0_name;
    }
    else
    {
        if (sGamepadDisplayKeyNames_5C9798.keys[*idx - 1].field_0_name[0])
        {
            ret = sGamepadDisplayKeyNames_5C9798.keys[*idx - 1].field_0_name;
        }
        else
        {
            if (controllerType == 2)
            {
                ret = sKeyboardDisplayKeyNames_5C9E30.keys[*idx - 1].field_0_name;
            }
        }
    }
    return ret;
}

bool InputObject::IsJoyStickAvailable()
{
    return sJoystickAvailable;
}

void InputObject::SetJoyStickEnabled(bool enabled)
{
    sJoystickEnabled = enabled && !GetGameAutoPlayer().IsHarnessReplay();
}

s32 Input_Remap_492680(InputCommands inputCmd)
{
    if (!Input_GetInputEnabled_4EDDE0())
    {
        return 0;
    }

    if (sJoystickEnabled)
    {
        f32 y2 = 0.0f;
        f32 x2 = 0.0f;
        f32 y1 = 0.0f;
        f32 x1 = 0.0f;
        u32 buttons = 0;
        Input_GetJoyState_460280(&x1, &y1, &x2, &y2, &buttons);

        // The SDL reader reports mapped button slots, including triggers that are physical axes.
        constexpr s32 bindingCount = ALIVE_COUNTOF(sGamePadBindings_5C98E0);
        buttons &= (1u << bindingCount) - 1u;
        if (buttons)
        {
            s32 bindIdx = 0;

            // get bindIdx from the mask
            for (bindIdx = 0; bindIdx < bindingCount; bindIdx++)
            {
                if ((1u << bindIdx) & buttons)
                {
                    break;
                }
            }

            // don't allow binding Speak I/II to any of the right-hand side action buttons
            if (inputCmd & (InputCommands::eLeftGameSpeak | InputCommands::eRightGameSpeak) && bindIdx < 4)
            {
                return 0;
            }

            // OG Bugfix:
            // Originally only the command that the key is being bound TO was reset.
            // By also resetting the command the key was bound FROM
            // (and only if it's a non-menu command), a situation can be
            // avoided where one key can be assigned to multiple commands.
            const u32 onlyNonMenuOriginalCommands = sGamePadBindings_5C98E0[bindIdx] & ~AllMenuCommandsMask;
            Input_ResetBinding_4925A0(inputCmd | onlyNonMenuOriginalCommands, 1);
            sGamePadBindings_5C98E0[bindIdx] |= inputCmd;
            Input_Init_Names_491870();
            return 2;
        }
    }

    // Find an "empty" key that is pressed
    s32 bindIdx = 0;
    while ((!sAllowedGameKeys_5C9D30[bindIdx] && bindIdx != VK_ESCAPE) || !Input_GetKeyState_4EDD20(bindIdx))
    {
        // Out of bounds
        if (++bindIdx >= 256)
        {
            return 0;
        }
    }

    // Out of bounds
    if (bindIdx >= 256)
    {
        return 0;
    }

    // Back can only be used to clear the binding, back it self can't be rebound
    if (bindIdx == VK_BACK)
    {
        Input_ResetBinding_4925A0(inputCmd, sJoystickEnabled);
        Input_Init_Names_491870();
        return -1;
    }

    // Escape can't be rebound
    if (bindIdx == VK_ESCAPE)
    {
        return -2;
    }

    if (sJoystickEnabled || !sAllowedGameKeys_5C9D30[bindIdx])
    {
        return 0;
    }

    // OG Bugfix:
    // Originally only the command that the key is being bound TO was reset.
    // By also resetting the command the key was bound FROM
    // (and only if it's a non-menu command), a situation can be
    // avoided where one key can be assigned to multiple commands.
    const u32 onlyNonMenuOriginalCommands = sKeyboardBindings_5C9930[bindIdx] & ~AllMenuCommandsMask;
    Input_ResetBinding_4925A0(inputCmd | onlyNonMenuOriginalCommands, 0);

    sKeyboardBindings_5C9930[bindIdx] |= inputCmd;
    Input_Init_Names_491870();
    return 1;
}

void Input_ResetBinding_4925A0(s32 input_command, s32 bIsGamePad)
{
    if (bIsGamePad)
    {
        for (s32 i = 0; i < 10; i++)
        {
            sGamePadBindings_5C98E0[i] &= ~input_command;
        }
    }
    else
    {
        for (s32 i = 0; i < 256; i++)
        {
            sKeyboardBindings_5C9930[i] &= ~input_command;
        }
    }
}

InputCommands Input_LoadSettingsIni_GetInputCommand_492B80(const char_type* pActionName)
{
    if (!_strcmpi(pActionName, "run"))
    {
        return InputCommands::eRun;
    }
    if (!_strcmpi(pActionName, "sneak"))
    {
        return InputCommands::eSneak;
    }
    if (!_strcmpi(pActionName, "jump"))
    {
        return InputCommands::eHop;
    }
    if (!_strcmpi(pActionName, "action"))
    {
        return InputCommands::eDoAction;
    }
    if (!_strcmpi(pActionName, "throw"))
    {
        return InputCommands::eThrowItem;
    }
    if (!_strcmpi(pActionName, "fart"))
    {
        return InputCommands::eFartOrRoll;
    }
    if (_strcmpi(pActionName, "speak1"))
    {
        return _strcmpi(pActionName, "speak2") != 0 ? static_cast<InputCommands>(0) : InputCommands::eRightGameSpeak;
    }
    return InputCommands::eLeftGameSpeak;
}

s32 Input_GetKeyboardKeyCode_492CA0(const char_type* keyName)
{
    for (s32 i = 0; i < 256; i++)
    {
        if (sKeyNames_5C9394[i] && !strcmpi(keyName, sKeyNames_5C9394[i]))
        {
            return i;
        }
    }

    return -1;
}

s32 Input_GetGamePadCode_492CF0(const char_type* buttonName)
{
    for (s32 i = 0; i < 10; i++)
    {
        if (sJoyButtonNames_5C9908[i] && !strcmpi(buttonName, sJoyButtonNames_5C9908[i]))
        {
            return i;
        }
    }

    return -1;
}

void Input_SetKeyboardBinding_493180(const char_type* pKeyName, s32 inputCommand)
{
    s32 keyCode = Input_GetKeyboardKeyCode_492CA0(pKeyName);
    if (keyCode >= 0)
    {
        Input_ResetBinding_4925A0(inputCommand, 0);
        sKeyboardBindings_5C9930[keyCode] = static_cast<InputCommands>(sKeyboardBindings_5C9930[keyCode] | inputCommand);
    }
}

void Input_SetGamePadBinding_4931D0(const char_type* pButtonName, s32 inputCommand)
{
    s32 gamePadCode = Input_GetGamePadCode_492CF0(pButtonName);
    Input_ResetBinding_4925A0(inputCommand, 1);
    if (gamePadCode >= 0)
    {
        sGamePadBindings_5C98E0[gamePadCode] = static_cast<InputCommands>(sGamePadBindings_5C98E0[gamePadCode] | inputCommand);
    }
}

union intOrBoolPointer
{
    intOrBoolPointer(bool* pBool)
        : boolVal(pBool)
    { }
    intOrBoolPointer(s32* pInt)
        : intVal(pInt)
    { }

    s32* intVal;
    bool* boolVal;
};

struct IniCustomSaveEntry final
{
    const char_type* name;
    intOrBoolPointer data;
    bool isBool;
};

bool gLatencyHack = true;

const std::vector<IniCustomSaveEntry> gCustomSaveEntries = {
#if USE_SDL2_SOUND
    {"reverb", {&gReverbEnabled}, true},
    {"audio_stereo", {&gAudioStereo}, true},
#endif
    {"latency_hack", {&gLatencyHack}, true},
};

const char_type* iniCategories[4] = {
    "Control",
    "Keyboard",
    "Gamepad",
    "Alive"};



// Resets the bindings a [Keyboard] (gamepad = 0) or [Gamepad] (gamepad = 1) section can rebind,
// so commands it leaves out don't keep a default binding on top of the ini's.
static void ResetIniBindings(s32 gamepad)
{
    Input_ResetBinding_4925A0(InputCommands::eRun, gamepad);
    Input_ResetBinding_4925A0(InputCommands::eSneak, gamepad);
    Input_ResetBinding_4925A0(InputCommands::eHop, gamepad);
    Input_ResetBinding_4925A0(InputCommands::eDoAction, gamepad);
    Input_ResetBinding_4925A0(InputCommands::eThrowItem, gamepad);
    Input_ResetBinding_4925A0(InputCommands::eFartOrRoll, gamepad);
    if (gamepad)
    {
        Input_ResetBinding_4925A0(InputCommands::eLeftGameSpeak, gamepad);
        Input_ResetBinding_4925A0(InputCommands::eRightGameSpeak, gamepad);
    }
}

static void NewParseSettingsIni(ResourceManagerWrapper& resMan)
{
    const std::string iniText = resMan.LoadSettingsIniText();
    std::vector<u8> iniBuffer(iniText.begin(), iniText.end());

    // Save the ini data to the recording or overwrite the data we read from
    // disk with the previously saved ini file data buffer that is in the recording
    // that we are playing back.
    // This prevents rebound keys/game pad input buttons etc from de-syncing the game
    // by changing the LED text size thus changing the number of rng calls and other annoyances.
    // Older recordings hold abe2.ini's text, which is in the same format.
    iniBuffer = GetGameAutoPlayer().RestoreFileBuffer(iniBuffer);

    const IniFile ini = IniFile::Parse(std::string(iniBuffer.begin(), iniBuffer.end()));

    // Sections are applied in file order, like the original parser. Others, e.g. [Display], are
    // someone else's.
    for (const IniFile::Section& section : ini.Sections())
    {
        LOG_INFO("Ini category: %s", section.mName.c_str());
        if (section.mName == iniCategories[0]) // Control
        {
            for (const IniFile::Entry& entry : section.mEntries)
            {
                if (entry.mKey == "controller" && entry.mValue == "Gamepad")
                {
                    sJoystickEnabled = true;
                }
                else if (entry.mKey == "controller" && entry.mValue == "Keyboard")
                {
                    sJoystickEnabled = false;
                }
            }
        }
        else if (section.mName == iniCategories[1]) // Keyboard
        {
            ResetIniBindings(0);
            for (const IniFile::Entry& entry : section.mEntries)
            {
                Input_SetKeyboardBinding_493180(entry.mValue.c_str(), Input_LoadSettingsIni_GetInputCommand_492B80(entry.mKey.c_str()));
            }
        }
        else if (section.mName == iniCategories[2]) // Gamepad
        {
            ResetIniBindings(1);
            for (const IniFile::Entry& entry : section.mEntries)
            {
                Input_SetGamePadBinding_4931D0(entry.mValue.c_str(), Input_LoadSettingsIni_GetInputCommand_492B80(entry.mKey.c_str()));
            }
        }
        else if (section.mName == iniCategories[3]) // Alive
        {
            for (const IniFile::Entry& entry : section.mEntries)
            {
                for (const IniCustomSaveEntry& s : gCustomSaveEntries)
                {
                    if (entry.mKey == s.name)
                    {
                        if (s.isBool)
                        {
                            *s.data.boolVal = entry.mValue == "true";
                        }
                        else // s32
                        {
                            *s.data.intVal = atoi(entry.mValue.c_str());
                        }
                        break;
                    }
                }
            }
        }
    }
}

// Adds "name = <binding>" for the command's keyboard (gamepad = 0) or gamepad (1) binding.
static void AddBinding(IniFile::Section& section, const char_type* name, const char_type* command, s32 gamepad)
{
    if (const char_type* btnString = Input_GetButtonString_492530(command, gamepad))
    {
        section.mEntries.push_back({name, btnString});
    }
}

void Input_SaveSettingsIni_Common(ResourceManagerWrapper& resMan)
{
    s32 prevJoyState = sJoystickEnabled;

    // Only the input sections are replaced; the rest of the file (e.g. [Display]) is kept.
    IniFile ini = resMan.LoadSettingsIni();

    // Control remap
    IniFile::Section control{iniCategories[0], {}};
    control.mEntries.push_back({"controller", sJoystickEnabled ? "Gamepad" : "Keyboard"});
    ini.ReplaceSection(std::move(control));

    sJoystickEnabled = false;

    // Keyboard remap
    IniFile::Section keyboard{iniCategories[1], {}};
    AddBinding(keyboard, "run", kRun, 0);
    AddBinding(keyboard, "sneak", kSneak, 0);
    AddBinding(keyboard, "jump", kJump, 0);
    AddBinding(keyboard, "action", kAction, 0);
    AddBinding(keyboard, "throw", kThrow, 0);
    AddBinding(keyboard, "fart", kFart, 0);
    ini.ReplaceSection(std::move(keyboard));

    sJoystickEnabled = true;

    // Gamepad remap
    IniFile::Section gamepad{iniCategories[2], {}};
    gamepad.mEntries.push_back({"buttons", std::to_string(sJoystickNumButtons_5C2EFC)});
    AddBinding(gamepad, "run", kRun, 1);
    AddBinding(gamepad, "sneak", kSneak, 1);
    AddBinding(gamepad, "jump", kJump, 1);
    AddBinding(gamepad, "action", kAction, 1);
    AddBinding(gamepad, "throw", kThrow, 1);
    AddBinding(gamepad, "fart", kFart, 1);
    AddBinding(gamepad, "speak1", kSpeak1, 1);
    AddBinding(gamepad, "speak2", kSpeak2, 1);
    ini.ReplaceSection(std::move(gamepad));

    sJoystickEnabled = prevJoyState;

    IniFile::Section alive{iniCategories[3], {}};
    for (const auto& s : gCustomSaveEntries)
    {
        alive.mEntries.push_back({s.name, s.isBool ? (*s.data.boolVal ? "true" : "false") : std::to_string(*s.data.intVal)});
    }
    ini.ReplaceSection(std::move(alive));

    if (!resMan.SaveSettingsIni(ini))
    {
        ALIVE_FATAL("Saving relive.ini failed");
    }

    Input_Init_Names_491870();
}

void Input_SaveSettingsIni_492840(ResourceManagerWrapper& resMan)
{
    Input_SaveSettingsIni_Common(resMan);
}

static void Input_LoadSettingsIni_492D40(ResourceManagerWrapper& resMan)
{
    NewParseSettingsIni(resMan);
}

struct PadMappingState
{
    u32 mLastRelease = 0;
    u32 mLastPress = 0;
    u32 mPrevious = 0;
    bool mAutoRun = false;
    bool mInitialized = false;
    OddyseeChantMapping mChant;
};

static PadMappingState sMixedMapping;
static PadMappingState sControllerMapping;
static bool sSampleControllerActions = false;
static bool sOddyseeSeparateChant = false;
static u32 sControllerActions = 0;
static OddyseeLoadSortButtons sOddyseeLoadSortButtons;

void Input_SetControllerSampling(bool enabled)
{
    sSampleControllerActions = enabled;
    sControllerActions = 0;
    sControllerMapping = {};
}

u32 Input_ControllerActions()
{
    return sControllerActions;
}

void Input_SetOddyseeSeparateChant(bool enabled)
{
    if (sOddyseeSeparateChant != enabled)
    {
        sOddyseeSeparateChant = enabled;
        sMixedMapping.mChant = {};
        sControllerMapping.mChant = {};
    }
}

u32 OddyseeChantMapping::MapPadChant(u32 buttons, bool allowPadChant, bool keyboardChant)
{
    constexpr u32 bumpers = (1u << 4) | (1u << 5);
    constexpr u32 triggers = (1u << 6) | (1u << 7);
    const u32 shoulders = buttons & (bumpers | triggers);
    const bool twoOrMore = (shoulders & (shoulders - 1)) != 0;
    const bool possession = allowPadChant && shoulders == triggers;
    const bool spirit = allowPadChant && shoulders == bumpers;

    // Overlap can interrupt chant output without releasing the shoulder gesture.
    // A later valid pair may resume ordinary chanting without arming a power.
    if (!twoOrMore)
    {
        mHadPadChant = false;
        if (!keyboardChant)
            mPossessionOnly = false;
    }
    else if (possession || (mHadPadChant && !spirit))
    {
        mPossessionOnly = true;
    }
    mHadPadChant |= possession || spirit;
    return possession || spirit ? eChant : 0u;
}

#if ORIGINAL_PS1_BEHAVIOR // OG Change - chant with any shoulder button combo
static bool IsChantingAnyShoulderButton(s32 shoulderButtonsPressedCount)
{
    return (shoulderButtonsPressedCount > 1);
}
#else
static bool IsChanting(s8 input_command_c_pressed, s8 input_command_delete_pressed)
{
    return (input_command_c_pressed && input_command_delete_pressed);
}
#endif

// Use the same mapping for the game and the controller-only sample. The
// latter starts with no keyboard actions and owns its own auto-run history.
static u32 MapPadActions(u32 actions, bool useGamepad, f32 x, f32 y, u32 buttons, PadMappingState& state)
{
    constexpr u32 directions = InputCommands::eUp | InputCommands::eDown | InputCommands::eLeft | InputCommands::eRight;
    const bool autoRunDisabled = (sGamepadCapFlags_5C2EF8 & eDisableAutoRun) != 0;
    if (useGamepad)
    {
        if (autoRunDisabled && sJoystickNumButtons_5C2EFC <= 4 && std::abs(static_cast<double>(x)) >= 0.75)
        {
            actions |= InputCommands::eRun;
        }
        if (x < -0.05f)
            actions |= InputCommands::eLeft;
        else if (x > 0.05f)
            actions |= InputCommands::eRight;
        if (y < -0.05f)
            actions |= InputCommands::eUp;
        else if (y > 0.05f)
            actions |= InputCommands::eDown;
    }

    const u32 separatePadChant = sOddyseeSeparateChant
        ? state.mChant.MapPadChant(useGamepad ? buttons : 0, !(actions & directions), (actions & eChant) != 0)
        : 0;
    if (useGamepad)
    {
        if (!(actions & directions))
        {
            bool leftSpeak = false;
            bool rightSpeak = false;
            s32 shoulders = 0;
            for (s32 i = 0; i < 10; ++i)
            {
                if (buttons & (1u << i))
                {
                    const u32 binding = sGamePadBindings_5C98E0[i];
                    leftSpeak |= (binding & InputCommands::eLeftGameSpeak) != 0;
                    rightSpeak |= (binding & InputCommands::eRightGameSpeak) != 0;
                    shoulders += (binding & InputCommands::eLeftGameSpeak) != 0;
                    shoulders += (binding & InputCommands::eRightGameSpeak) != 0;
                    shoulders += (binding & InputCommands::eRun) != 0;
                    shoulders += (binding & InputCommands::eSneak) != 0;
                }
            }

#if ORIGINAL_PS1_BEHAVIOR
            const bool classicChant = IsChantingAnyShoulderButton(shoulders);
#else
            const bool classicChant = IsChanting(leftSpeak, rightSpeak);
#endif
            if (sOddyseeSeparateChant ? separatePadChant != 0 : classicChant)
            {
                actions |= InputCommands::eChant;
            }
            else if (leftSpeak || rightSpeak)
            {
                if (buttons & InputCommands::eUp)
                    actions |= leftSpeak ? InputCommands::eGameSpeak2 : InputCommands::eGameSpeak8;
                if (buttons & InputCommands::eDown)
                    actions |= leftSpeak ? InputCommands::eGameSpeak3 : InputCommands::eGameSpeak5;
                if (buttons & InputCommands::eLeft)
                    actions |= leftSpeak ? InputCommands::eGameSpeak4 : InputCommands::eGameSpeak7;
                if (buttons & InputCommands::eRight)
                    actions |= leftSpeak ? InputCommands::eGameSpeak1 : InputCommands::eGameSpeak6;
                buttons &= ~directions;
            }
        }

        for (s32 i = 0; i < 10; ++i)
        {
            if (buttons & (1u << i))
            {
                const u32 binding = sGamePadBindings_5C98E0[i];
                actions |= sOddyseeSeparateChant ? binding & ~eChant : binding;
            }
        }

        if (sJoystickNumButtons_5C2EFC <= 6)
        {
            constexpr u32 horizontal = InputCommands::eLeft | InputCommands::eRight;
            if (!autoRunDisabled && ((actions ^ state.mPrevious) & horizontal))
            {
                const u32 now = SYS_GetTicks();
                state.mAutoRun = false;
                if (!(state.mPrevious & horizontal))
                {
                    state.mAutoRun = state.mLastRelease - state.mLastPress <= 220
                        && now - state.mLastRelease <= 220;
                    state.mLastPress = now;
                }
                if (!(actions & horizontal))
                {
                    state.mLastRelease = now;
                }
            }
            if (state.mAutoRun)
            {
                actions |= InputCommands::eRun;
            }
        }
    }

    if (sOddyseeSeparateChant && (actions & eChant) && state.mChant.PossessionOnly())
        actions |= eAOPossessionChant;

    constexpr u32 vertical = InputCommands::eUp | InputCommands::eDown;
    constexpr u32 horizontal = InputCommands::eLeft | InputCommands::eRight;
    if ((actions & vertical) == vertical)
        actions &= ~vertical;
    if ((actions & horizontal) == horizontal)
        actions &= ~horizontal;
    state.mPrevious = actions;
    return actions;
}

static void InitializePadMapping(PadMappingState& state)
{
    if (!state.mInitialized)
    {
        state.mInitialized = true;
        state.mLastRelease = SYS_GetTicks() - 55;
        state.mLastPress = state.mLastRelease - 55;
    }
}

s32 Input_Convert_KeyboardGamePadInput_To_Internal_Format_492150()
{
    sControllerActions = 0;
    if (!Input_GetInputEnabled_4EDDE0())
    {
        return 0;
    }

    InitializePadMapping(sMixedMapping);
    u32 keyboardActions = 0;
    u32 buttons = 0;
    f32 x = 0.0f;
    f32 y = 0.0f;
    bool useGamepad = false;

    // Ignore the keyboard while the window is unfocused, a key released elsewhere would stay down.
    if (SDL_GetKeyboardFocus() || GetGameAutoPlayer().UsesScriptedKeyboard())
    {
        for (s32 i = 0; i < 256; ++i)
        {
            if (sKeyboardBindings_5C9930[i] && Input_IsVKPressed_4EDD40(i))
            {
                keyboardActions |= sKeyboardBindings_5C9930[i];
            }
        }

        useGamepad = sJoystickEnabled;
        if (useGamepad)
        {
            f32 rightX = 0.0f;
            f32 rightY = 0.0f;
            Input_GetJoyState_460280(&x, &y, &rightX, &rightY, &buttons);
        }

        // Sample Sort with the mapped actions so its edge can consume the same menu update.
        sOddyseeLoadSortButtons.mKeyboardS = (sInputKeyStates_BD2F60['S'] & 0x80) != 0;
        sOddyseeLoadSortButtons.mGamepadWest = useGamepad && (buttons & (1u << kGamepadWestButtonIndex)) != 0;
    }

    if (sSampleControllerActions)
    {
        InitializePadMapping(sControllerMapping);
        sControllerActions = MapPadActions(0, useGamepad, x, y, buttons, sControllerMapping);
    }
    return static_cast<s32>(MapPadActions(keyboardActions, useGamepad, x, y, buttons, sMixedMapping));
}

void Input_SetCallback_4FA910(t_InputCallback pFunc)
{
    sInputCallbackFunc_BD1870 = pFunc;
}

void Input_45FDF0(f32 x, f32 y, s32 a3, bool cap_has_r)
{
    if (sJoystickNumButtons_5C2EFC == 4 && (a3 || cap_has_r))
    {
        bAbsX_5C2EE8 = 0;
        bAbsY_5C2EA4 = 0;
        bAutoX_5C2EE4 = 0;
        bAutoY_5C2EF0 = 0;
        if (a3)
        {
            bAutoX_5C2EE4 = 1;
            sJoystickNumButtons_5C2EFC = 5;
            if (x <= -0.25f || x >= 0.25f)
            {
                bAbsX_5C2EE8 = 1;
                if (x <= 0.0f)
                {
                    bAbsX_5C2EE8 = 0;
                }
            }
            else
            {
                sJoystickNumButtons_5C2EFC = 6;
                bAutoX_5C2EE4 = 2;
            }
        }
        if (cap_has_r)
        {
            bAutoY_5C2EF0 = 1;
            ++sJoystickNumButtons_5C2EFC;
            if (y <= -0.25f || y >= 0.25f)
            {
                bAbsY_5C2EA4 = 1;
                if (y <= 0.0f)
                {
                    bAbsY_5C2EA4 = 0;
                }
            }
            else
            {
                bAutoY_5C2EF0 = 2;
                ++sJoystickNumButtons_5C2EFC;
            }
        }
    }
}

void Input_InitJoyStick_460080()
{
    // Added because sometimes joyGetDevCapsA hangs on Win10 1809.
    // Not too worried about this given all of this will be replaced with SDL2 at some point.
    TRACE_ENTRYEXIT;

    if (pSDLController)
    {
        StopGamepadRumble();
        SDL_CloseGamepad(pSDLController);
        pSDLController = nullptr;
    }
    sJoystickAvailable = false;
    if (GetGameAutoPlayer().IsHarnessReplay())
    {
        return;
    }
    SDL_AddGamepadMappingsFromFile("gamecontrollerdb.txt");

#if MOBILE
    gTouchController->Init();
#endif

    sGamepadCapFlags_5C2EF8 |= eDisableAutoRun;

    s32 joystickCount;
    SDL_JoystickID* joysticks = SDL_GetJoysticks(&joystickCount);

    LOG_INFO("SDL_NumJoysticks: %d", joystickCount);
    for (s32 i = 0; i < joystickCount; i++)
    {
        SDL_JoystickID id = joysticks[i];

        if (SDL_IsGamepad(id))
        {
            pSDLController = SDL_OpenGamepad(id);
            if (pSDLController)
            {
                LOG_INFO("Controller name is %s", SDL_GetGamepadName(pSDLController));

                sJoystickAvailable = true;

                memset(sGamePadStr_55E85C, 0, ALIVE_COUNTOF(sGamePadStr_55E85C));

                // Copy up to buffer size - 1 else if the buffer is full of chars there won't be a null terminator
                strncpy(sGamePadStr_55E85C, SDL_GetGamepadName(pSDLController), ALIVE_COUNTOF(sGamePadStr_55E85C) - 1);

                //TODO add binding
                break;
            }
            else
            {
                LOG_ERROR("Could not open SDL GamePad %d %s", i, SDL_GetError());
            }
        }
        else
        {
            LOG_INFO("Item %d is not a game controller", i);
        }
    }

    SDL_free(joysticks);
}

void Input_Init(ResourceManagerWrapper& resMan)
{
    // This seems so stupid
    strncpy(sGamePadStr_555708, sGamePadStr_55E85C, 32u);
    strncpy(sGamePadStr_55E85C, sGamePadStr_555708, 32u);

    memset(sKeyNames_5C9394, 0, 1024);
    memset(sAllowedGameKeys_5C9D30, 0, 256);

    sAllowedGameKeys_5C9D30[VK_SHIFT] = 1;
    sAllowedGameKeys_5C9D30[VK_CONTROL] = 1;
    sAllowedGameKeys_5C9D30[VK_MENU] = 1;
    sAllowedGameKeys_5C9D30[VK_BACK] = 1;
    sAllowedGameKeys_5C9D30[VK_INSERT] = 1;
    sAllowedGameKeys_5C9D30[VK_DELETE] = 1;
    sAllowedGameKeys_5C9D30[VK_HOME] = 1;
    sAllowedGameKeys_5C9D30[VK_END] = 1;
    sAllowedGameKeys_5C9D30[VK_PRIOR] = 1;
    sAllowedGameKeys_5C9D30[VK_NEXT] = 1;
    sAllowedGameKeys_5C9D30[VK_SPACE] = 1;
    sAllowedGameKeys_5C9D30['A'] = 1;
    sAllowedGameKeys_5C9D30['B'] = 1;
    sAllowedGameKeys_5C9D30['C'] = 1;
    sAllowedGameKeys_5C9D30['D'] = 1;
    sAllowedGameKeys_5C9D30['E'] = 1;
    sAllowedGameKeys_5C9D30['F'] = 1;
    sAllowedGameKeys_5C9D30['G'] = 1;
    sAllowedGameKeys_5C9D30['H'] = 1;
    sAllowedGameKeys_5C9D30['I'] = 1;
    sAllowedGameKeys_5C9D30['J'] = 1;
    sAllowedGameKeys_5C9D30['K'] = 1;
    sAllowedGameKeys_5C9D30['L'] = 1;
    sAllowedGameKeys_5C9D30['M'] = 1;
    sAllowedGameKeys_5C9D30['N'] = 1;
    sAllowedGameKeys_5C9D30['O'] = 1;
    sAllowedGameKeys_5C9D30['P'] = 1;
    sAllowedGameKeys_5C9D30['Q'] = 1;
    sAllowedGameKeys_5C9D30['R'] = 1;
    sAllowedGameKeys_5C9D30['S'] = 1;
    sAllowedGameKeys_5C9D30['T'] = 1;
    sAllowedGameKeys_5C9D30['U'] = 1;
    sAllowedGameKeys_5C9D30['V'] = 1;
    sAllowedGameKeys_5C9D30['W'] = 1;
    sAllowedGameKeys_5C9D30['X'] = 1;
    sAllowedGameKeys_5C9D30['Y'] = 1;
    sAllowedGameKeys_5C9D30['Z'] = 1;
    sAllowedGameKeys_5C9D30['9'] = 1;
    sAllowedGameKeys_5C9D30[VK_SEPARATOR] = 1;
    sAllowedGameKeys_5C9D30[VK_DECIMAL] = 1;
    sAllowedGameKeys_5C9D30[0] = 1;

    sKeyNames_5C9394[VK_UP] = kAllYa;
    sKeyNames_5C9394[VK_DOWN] = kSorry;
    sKeyNames_5C9394[VK_LEFT] = kStopIt;
    sKeyNames_5C9394[VK_RIGHT] = kChant;
    sKeyNames_5C9394[VK_SHIFT] = "shift";
    sKeyNames_5C9394[VK_CONTROL] = "ctrl";
    sKeyNames_5C9394[VK_RETURN] = "enter";
    sKeyNames_5C9394[VK_ESCAPE] = "esc";
    sKeyNames_5C9394[VK_BACK] = "bkspc";
    sKeyNames_5C9394[VK_INSERT] = "ins";
    sKeyNames_5C9394[VK_DELETE] = "del";
    sKeyNames_5C9394[VK_HOME] = "home";
    sKeyNames_5C9394[VK_END] = "end";
    sKeyNames_5C9394[VK_PRIOR] = "pgup";
    sKeyNames_5C9394[VK_NEXT] = "pgdn";
    sKeyNames_5C9394[VK_SPACE] = "space";
    sKeyNames_5C9394[VK_MENU] = "alt";
    sKeyNames_5C9394[VK_TAB] = "tab";
    sKeyNames_5C9394['A'] = "A";
    sKeyNames_5C9394['B'] = "B";
    sKeyNames_5C9394['C'] = "C";
    sKeyNames_5C9394['D'] = "D";
    sKeyNames_5C9394['E'] = "E";
    sKeyNames_5C9394['F'] = "F";
    sKeyNames_5C9394['G'] = "G";
    sKeyNames_5C9394['H'] = "H";
    sKeyNames_5C9394['I'] = "I";
    sKeyNames_5C9394['J'] = "J";
    sKeyNames_5C9394['K'] = "K";
    sKeyNames_5C9394['L'] = "L";
    sKeyNames_5C9394['M'] = "M";
    sKeyNames_5C9394['N'] = "N";
    sKeyNames_5C9394['O'] = "O";
    sKeyNames_5C9394['P'] = "P";
    sKeyNames_5C9394['Q'] = "Q";
    sKeyNames_5C9394['R'] = "R";
    sKeyNames_5C9394['S'] = "S";
    sKeyNames_5C9394['T'] = "T";
    sKeyNames_5C9394['U'] = "U";
    sKeyNames_5C9394['V'] = "V";
    sKeyNames_5C9394['W'] = "W";
    sKeyNames_5C9394['X'] = "X";
    sKeyNames_5C9394['Y'] = "Y";
    sKeyNames_5C9394['Z'] = "Z";
    sKeyNames_5C9394['0'] = "0";
    sKeyNames_5C9394['1'] = "1";
    sKeyNames_5C9394['2'] = "2";
    sKeyNames_5C9394['3'] = "3";
    sKeyNames_5C9394['4'] = "4";
    sKeyNames_5C9394['5'] = "5";
    sKeyNames_5C9394['6'] = "6";
    sKeyNames_5C9394['7'] = "7";
    sKeyNames_5C9394['8'] = "8";
    sKeyNames_5C9394['9'] = "9";
    sKeyNames_5C9394[VK_SEPARATOR] = ",";
    sKeyNames_5C9394[VK_DECIMAL] = ".";
    sKeyNames_5C9394[0] = "\\";
    sKeyNames_5C9394[VK_NUMPAD0] = "0";
    sKeyNames_5C9394[VK_NUMPAD1] = "1";
    sKeyNames_5C9394[VK_NUMPAD2] = "2";
    sKeyNames_5C9394[VK_NUMPAD3] = "3";
    sKeyNames_5C9394[VK_NUMPAD4] = "4";
    sKeyNames_5C9394[VK_NUMPAD5] = "5";
    sKeyNames_5C9394[VK_NUMPAD6] = "6";
    sKeyNames_5C9394[VK_NUMPAD7] = "7";
    sKeyNames_5C9394[VK_NUMPAD8] = "8";
    // Og game is missing vk_numpad 9 ? :s

//TODO Mlg hax
    sJoyButtonNames_5C9908[0] = "X";
    sJoyButtonNames_5C9908[1] = "A";
    sJoyButtonNames_5C9908[2] = "B";
    sJoyButtonNames_5C9908[3] = "Y";
    sJoyButtonNames_5C9908[4] = "LB";
    sJoyButtonNames_5C9908[5] = "RB";
    sJoyButtonNames_5C9908[6] = "LT";
    sJoyButtonNames_5C9908[7] = "RT";
    sJoyButtonNames_5C9908[8] = "";
    sJoyButtonNames_5C9908[9] = "";


    Input_InitJoyStick_460080();
    memset(sKeyboardBindings_5C9930, 0, sizeof(*sKeyboardBindings_5C9930) * 256);

    for (InputBinding* kb = sDefaultKeyboardBindings_55EAD8; kb->key; kb++)
    {
        sKeyboardBindings_5C9930[kb->key] = kb->command;
    }

    memcpy(sGamePadBindings_5C98E0, sDefaultGamepadBindings_55EA2C, ALIVE_ARY_SIZEOF(sDefaultGamepadBindings_55EA2C));
    Input_LoadSettingsIni_492D40(resMan);
    Input_Init_Names_491870();
    Input_SetCallback_4FA910(Input_Convert_KeyboardGamePadInput_To_Internal_Format_492150);
}

u32 Input_GetLastPressedKey_492610()
{
    if (!sIsAKeyDown)
    {
        return 0;
    }

    const u32 lastVKeyPressed = sLastPressedKey;

    sIsAKeyDown = false;
    sLastPressedKey = 0;

    return lastVKeyPressed;
}

void Input_Reset_492660()
{
    Input_EnableInput_4EDDD0();
    Input_InitKeyStateArray_4EDD60();
}

u32 Input_IsChanting()
{
    return (Input().mPads[0].mRawInput & InputCommands::eChant) == InputCommands::eChant;
}

// Zeros the input key state array.
void Input_InitKeyStateArray_4EDD60()
{
    memset(sInputKeyStates_BD2F60, 0, 256u);
}

void Input_SetKeyState(s32 key, s8 bIsDown)
{
    if (bIsDown)
    {
        sInputKeyStates_BD2F60[key] = 0x81;
    }
    else
    {
        sInputKeyStates_BD2F60[key] &= 1u;
    }
}

// Returns true if a key was just pressed down.
bool Input_IsVKPressed_4EDD40(s32 key)
{
    const auto keyState = sInputKeyStates_BD2F60[key];

    if (!keyState)
    {
        return false;
    }

    sInputKeyStates_BD2F60[key] = keyState & 0x80;

    return true;
}

OddyseeLoadSortButtons Input_ReadOddyseeLoadSortButtons()
{
    return sOddyseeLoadSortButtons;
}

s32 Input_Read_Pad(s32 padNum)
{
    if (!sReadPadEnable_BD1874 || (padNum != 0) != (Input_GetKeyState_4EDD20(VK_F2) != 0))
    {
        return 0;
    }

    if (sInputCallbackFunc_BD1870)
    {
        sLastPad_Input_BD1878 = sInputCallbackFunc_BD1870(); // usually pointer to Input_Convert_KeyboardGamePadInput_To_Internal_Format_492150
    }

#if MOBILE
    gTouchController->Update();
#endif

    return sLastPad_Input_BD1878;
}


InputObject& Input()
{
    return sInputObject;
}

void Input_Pads_Reset_4FA960()
{
    sLastPad_Input_BD1878 = 0;
    sReadPadEnable_BD1874 = true;
}

bool InputObject::IsJoyStickEnabled() const
{
    return sJoystickEnabled;
}

bool InputObject::IsGamepadConnected() const
{
    return pSDLController && SDL_GamepadConnected(pSDLController);
}

void InputObject::SetGamepadRumbleEnabled(bool enabled)
{
    if (sGamepadRumbleEnabled != enabled)
    {
        sGamepadRumbleEnabled = enabled;
        if (!enabled)
        {
            StopGamepadRumble();
        }
    }
}

s32 InputObject::IsDemoPlaying()
{
    return mbDemoPlaying;
}

void InputObject::UnsetDemoPlaying()
{
    mbDemoPlaying = false;
}

void InputObject::InitDemo(const std::string& demoJson)
{
    mDemoCommandIndex = 0;

    sDemoData = nlohmann::json::parse(demoJson);
    
    mbDemoPlaying = true;
    mCommandDuration = 0;
}
#include <assert.h>

// BC break of Update_45F040
static void SetPadState(PSX_Pad& pad, u32 actions, u32 previous)
{
    static constexpr u8 directionTable[] = {
        0, 64, 192, 0, 128, 96, 160, 128, 0, 32, 224, 0, 0, 64, 192, 0,
    };
    pad.mPreviousInput = previous;
    pad.mRawInput = actions;
    pad.mReleased = previous & ~actions;
    pad.mPressed = actions & ~previous;
    pad.mDir = directionTable[actions & 0xF];
}

void InputObject::SetGameplayPad(u32 actions, u32 previous)
{
    SetPadState(mPads[0], actions, previous);
    SetPadState(mPads[1], 0, 0);
}

void InputObject::Update(BaseGameAutoPlayer& autoPlayer)
{
    sControllerActions = 0;
    sOddyseeLoadSortButtons = {};

    mPads[0].mPreviousInput = mPads[0].mRawInput;
    mPads[0].mRawInput = autoPlayer.GetInput(0);

    if (IsDemoPlaying())
    {
        // Stop if any button on any pad is pressed
        if (mPads[sCurrentControllerIndex].mRawInput)
        {
            bLongerTimeoutToNextDemo = 0;
            UnsetDemoPlaying();
            return;
        }

        if (sGnFrame >= mCommandDuration)
        {
            const auto& command = sDemoData["commands"][mDemoCommandIndex];
            mCommand = command["command_bits"].template get<u32>();
            mCommandDuration = sGnFrame + command["command_duration"].template get<u32>();

            // End demo/quit command
            if (++mDemoCommandIndex > sDemoData["commands"].size() - 1)
            {
                UnsetDemoPlaying();
            }
        }

        // Will do nothing if we hit the end command..
        if (IsDemoPlaying())
        {
            mPads[0].mRawInput = PsxButtonsToKeyboardInput(mCommand);
        }
    }

    SetPadState(mPads[0], mPads[0].mRawInput, mPads[0].mPreviousInput);
    SetPadState(mPads[1], autoPlayer.GetInput(1), mPads[1].mRawInput);
}

u32 InputObject::PsxButtonsToKeyboardInput(u32 cmd)
{
    u32 shoulderButtonsPressedCount = 0;

    if (cmd & PsxButtonBits::eL2)
    {
        ++shoulderButtonsPressedCount;
    }

    if (cmd & PsxButtonBits::eR2)
    {
        ++shoulderButtonsPressedCount;
    }

    if (cmd & PsxButtonBits::eL1)
    {
        ++shoulderButtonsPressedCount;
    }

    if (cmd & PsxButtonBits::eR1)
    {
        ++shoulderButtonsPressedCount;
    }

    if (shoulderButtonsPressedCount > 1) // Any 2 shoulder button combo = chanting
    {
        return InputCommands::eChant;
    }

    u32 rawInput = 0;
    if (cmd & PsxButtonBits::eDPadUp)
    {
        rawInput |= InputCommands::eUp;
    }

    if (cmd & PsxButtonBits::eDPadRight)
    {
        rawInput |= InputCommands::eRight;
    }

    if (cmd & PsxButtonBits::eDPadDown)
    {
        rawInput |= InputCommands::eDown;
    }

    if (cmd & PsxButtonBits::eDPadLeft)
    {
        rawInput |= InputCommands::eLeft;
    }

    if (cmd & PsxButtonBits::eR1)
    {
        rawInput |= InputCommands::eRun;
    }

    if (cmd & PsxButtonBits::eR2)
    {
        rawInput |= InputCommands::eSneak;
    }

    if (cmd & PsxButtonBits::eL1)
    {
        if (cmd & PsxButtonBits::eTriangle)
        {
            rawInput |= InputCommands::eGameSpeak1;
        }

        if (cmd & PsxButtonBits::eCircle)
        {
            rawInput |= InputCommands::eGameSpeak4;
        }

        if (cmd & PsxButtonBits::eCross)
        {
            rawInput |= InputCommands::eGameSpeak3;
        }

        if (cmd & PsxButtonBits::eSquare)
        {
            rawInput |= InputCommands::eGameSpeak2;
        }
    }
    else if (cmd & PsxButtonBits::eL2)
    {
        if (cmd & PsxButtonBits::eTriangle)
        {
            rawInput |= InputCommands::eGameSpeak6;
        }

        if (cmd & PsxButtonBits::eCircle)
        {
            rawInput |= InputCommands::eGameSpeak7;
        }

        if (cmd & PsxButtonBits::eCross)
        {
            rawInput |= InputCommands::eGameSpeak5;
        }

        if (cmd & PsxButtonBits::eSquare)
        {
            rawInput |= InputCommands::eGameSpeak8;
        }
    }
    else // No shoulder buttons
    {
        if (cmd & PsxButtonBits::eTriangle)
        {
            rawInput |= InputCommands::eHop;
        }

        if (cmd & PsxButtonBits::eCircle)
        {
            rawInput |= InputCommands::eThrowItem;
        }

        if (cmd & PsxButtonBits::eCross)
        {
            rawInput |= InputCommands::eFartOrRoll;
        }

        if (cmd & PsxButtonBits::eSquare)
        {
            rawInput |= InputCommands::eDoAction;
        }
    }

    return rawInput;
}

// apparently we don't convert movement and some other inputs due to the
// OG function return size limit
s8 InputObject::KeyboardInputToPsxButtons_45EF70(s32 cmd)
{
    s8 result = 0;
    if (cmd & 1)
    {
        result = 0;
    }

    if (cmd & InputCommands::eChant)
    {
        result |= PsxButtonBits::eL1 + PsxButtonBits::eL2;
    }

    if (cmd & InputCommands::eHop)
    {
        result |= PsxButtonBits::eTriangle;
    }

    if (cmd & InputCommands::eThrowItem)
    {
        result |= PsxButtonBits::eCircle;
    }

    if (cmd & InputCommands::eFartOrRoll)
    {
        result |= PsxButtonBits::eCross;
    }

    if (cmd & InputCommands::eDoAction)
    {
        result |= PsxButtonBits::eSquare;
    }

    if (cmd & InputCommands::eGameSpeak1)
    {
        result |= PsxButtonBits::eL1 + PsxButtonBits::eTriangle;
    }

    if (cmd & InputCommands::eGameSpeak2)
    {
        result |= PsxButtonBits::eL1 + PsxButtonBits::eSquare;
    }

    if (cmd & InputCommands::eGameSpeak3)
    {
        result |= PsxButtonBits::eL1 + PsxButtonBits::eCross;
    }

    if (cmd & InputCommands::eGameSpeak4)
    {
        result |= PsxButtonBits::eL1 + PsxButtonBits::eCircle;
    }

    if (cmd & InputCommands::eGameSpeak5)
    {
        result |= PsxButtonBits::eL2 + PsxButtonBits::eCross;
    }

    if (cmd & InputCommands::eGameSpeak6)
    {
        result |= PsxButtonBits::eL2 + PsxButtonBits::eTriangle;
    }

    if (cmd & InputCommands::eGameSpeak7)
    {
        result |= PsxButtonBits::eL2 + PsxButtonBits::eCircle;
    }

    if (cmd & InputCommands::eGameSpeak8)
    {
        result |= PsxButtonBits::eL2 + PsxButtonBits::eSquare;
    }

    return result;
}

void InputObject::ShutDown_45F020()
{
#if MOBILE
    gTouchController->Close();
    gTouchController = nullptr;
#endif
}

bool InputObject::IsAnyHeld(u32 command)
{
    return (mPads[sCurrentControllerIndex].mRawInput & command) != 0;
}

bool InputObject::IsAnyPressed(u32 command)
{
    return (mPads[sCurrentControllerIndex].mPressed & command) != 0;
}

bool InputObject::IsAnyReleased(u32 keys)
{
    return (mPads[sCurrentControllerIndex].mReleased & keys) != 0;
}

u32 InputObject::GetHeld()
{
    return mPads[sCurrentControllerIndex].mRawInput;
}
u32 InputObject::GetPressed()
{
    return mPads[sCurrentControllerIndex].mPressed;
}
u32 InputObject::GetReleased()
{
    return mPads[sCurrentControllerIndex].mReleased;
}
