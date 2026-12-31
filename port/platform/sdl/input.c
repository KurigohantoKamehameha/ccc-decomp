#include "input.h"

#include "../../language.h"
#include "../platform.h"

#define TRIGGER_PULLED 16000

typedef struct FixedKey {
    SDL_Scancode key;
    InputAction action;
} FixedKey;

// These always work as well, unless the player gives them another meaning.
static const FixedKey s_FixedKeys[] = {
    {SDL_SCANCODE_SPACE, INPUT_CIRCLE},
    {SDL_SCANCODE_ESCAPE, INPUT_CROSS},
    // Where other games have it, for the log of a scene
    {SDL_SCANCODE_B, INPUT_SQUARE},
};

static const uint32_t s_Bits[INPUT_BUTTON_COUNT] = {
    [INPUT_UP] = PAD_UP,
    [INPUT_DOWN] = PAD_DOWN,
    [INPUT_LEFT] = PAD_LEFT,
    [INPUT_RIGHT] = PAD_RIGHT,
    [INPUT_CIRCLE] = PAD_CIRCLE,
    [INPUT_CROSS] = PAD_CROSS,
    [INPUT_SQUARE] = PAD_SQUARE,
    [INPUT_TRIANGLE] = PAD_TRIANGLE,
    [INPUT_L] = PAD_L,
    [INPUT_R] = PAD_R,
    [INPUT_START] = PAD_START,
    [INPUT_SELECT] = PAD_SELECT,
};

static int s_IsCapturing;
static PlatformDevice s_CapturedDevice;
static int s_Captured;
static int s_IsSilent;

static int IsChosen(SDL_Scancode key)
{
    int i;
    for (i = 0; i < INPUT_COUNT; i++) {
        if (Settings_Get(SETTING_KEYS + i) == (int)key)
            return 1;
    }
    return 0;
}

// Outside Japan × means yes and ○ means no. Keys have no such signs on them, so theirs keep their meaning.
static uint32_t PutConfirm(uint32_t buttons, int isSwapped)
{
    const uint32_t both = PAD_CIRCLE | PAD_CROSS;
    if (Language_Get() == LANGUAGE_ENGLISH)
        isSwapped = !isSwapped;
    return isSwapped && buttons & both && (buttons & both) != both ? buttons ^ both : buttons;
}

uint32_t Input_GetKeyButtons(SDL_Scancode key)
{
    uint32_t buttons = 0;
    unsigned int i;
    for (i = 0; i < INPUT_BUTTON_COUNT; i++) {
        if (Settings_Get(SETTING_KEYS + i) == (int)key)
            buttons |= s_Bits[i];
    }
    for (i = 0; i < SDL_arraysize(s_FixedKeys); i++) {
        if (s_FixedKeys[i].key == key && !IsChosen(key))
            buttons |= s_Bits[s_FixedKeys[i].action];
    }
    return buttons;
}

int Input_IsKeyHeld(InputAction action)
{
    int count;
    const bool *keys = SDL_GetKeyboardState(&count);
    const int key = Settings_Get(SETTING_KEYS + action);
    return key && key < count && keys[key];
}

static int IsHeld(SDL_Gamepad *gamepad, int code)
{
    if (code >= PLATFORM_FIRST_TRIGGER)
        return SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER + code - PLATFORM_FIRST_TRIGGER) > TRIGGER_PULLED;
    return code && SDL_GetGamepadButton(gamepad, code - 1);
}

int Input_IsGamepadHeld(SDL_Gamepad *gamepad, InputAction action)
{
    return gamepad && IsHeld(gamepad, Settings_Get(SETTING_BUTTONS + action));
}

uint32_t Input_GetGamepadButtons(SDL_Gamepad *gamepad)
{
    uint32_t buttons = 0;
    int i;
    for (i = 0; i < INPUT_BUTTON_COUNT; i++) {
        if (Input_IsGamepadHeld(gamepad, i))
            buttons |= s_Bits[i];
    }
    return PutConfirm(buttons, Settings_Get(SETTING_SWAPS_CONFIRM));
}

static uint32_t s_Actions;

void Input_NoteKey(SDL_Scancode key)
{
    int i;
    for (i = INPUT_AUTO; i < INPUT_BUTTON_COUNT; i++) {
        if (Settings_Get(SETTING_KEYS + i) == (int)key)
            s_Actions |= 1u << i;
    }
}

void Input_NoteGamepad(SDL_Gamepad *gamepad)
{
    static uint32_t held;
    uint32_t now = 0;
    int i;
    for (i = INPUT_AUTO; i < INPUT_BUTTON_COUNT; i++) {
        if (Input_IsGamepadHeld(gamepad, i))
            now |= 1u << i;
    }
    if (!Input_IsSilent(gamepad))
        s_Actions |= now & ~held;
    held = now;
}

int Platform_TakeAction(int action)
{
    const uint32_t bit = 1u << action;
    const int isPressed = (s_Actions & bit) != 0;
    s_Actions &= ~bit;
    return isPressed;
}

void Platform_StartCapture(PlatformDevice device)
{
    s_CapturedDevice = device;
    s_Captured = 0;
    s_IsCapturing = s_IsSilent = 1;
}

int Platform_GetCaptured(void)
{
    return s_Captured;
}

static void Take(int code)
{
    s_Captured = code;
    s_IsCapturing = 0;
}

int Input_Capture(const SDL_Event *event)
{
    const int isGamepad = s_CapturedDevice == PLATFORM_DEVICE_GAMEPAD;
    if (!s_IsCapturing)
        return 0;
    if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat) {
        const SDL_Scancode key = event->key.scancode;
        // These belong to the window.
        if (key == SDL_SCANCODE_F11 || key == SDL_SCANCODE_F12 || key == SDL_SCANCODE_LALT || key == SDL_SCANCODE_RALT)
            return 0;
        if (key == SDL_SCANCODE_ESCAPE)
            Take(-1);
        else if (!isGamepad)
            Take(key);
    } else if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        Take(-1);
    } else if (isGamepad && event->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        Take(event->gbutton.button + 1);
    } else if (isGamepad && event->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && event->gaxis.axis >= SDL_GAMEPAD_AXIS_LEFT_TRIGGER
        && event->gaxis.value > TRIGGER_PULLED) {
        Take(PLATFORM_FIRST_TRIGGER + event->gaxis.axis - SDL_GAMEPAD_AXIS_LEFT_TRIGGER);
    } else {
        return 0;
    }
    return 1;
}

int Input_IsSilent(SDL_Gamepad *gamepad)
{
    int count, i;
    const bool *keys = SDL_GetKeyboardState(&count);
    if (!s_IsSilent || s_IsCapturing)
        return s_IsSilent;
    for (i = 0; i < count; i++) {
        if (keys[i])
            return 1;
    }
    for (i = 1; gamepad && i < PLATFORM_FIRST_TRIGGER + 2; i++) {
        if ((i <= SDL_GAMEPAD_BUTTON_COUNT || i >= PLATFORM_FIRST_TRIGGER) && IsHeld(gamepad, i))
            return 1;
    }
    s_IsSilent = SDL_GetMouseState(0, 0) != 0;
    return s_IsSilent;
}

static int IsPlain(const char *text)
{
    while (*text > ' ' || *text == ' ')
        text++;
    return !*text;
}

static void GetKeyName(int code, char *name, int size)
{
    const char *found = SDL_GetKeyName(SDL_GetKeyFromScancode(code, SDL_KMOD_NONE, false));
    // The font of the game does not have the letters of every language.
    if (!found[0] || !IsPlain(found))
        found = SDL_GetScancodeName(code);
    SDL_strlcpy(name, found, size);
}

static SDL_GamepadType GetGamepadType(void)
{
    int count = 0;
    SDL_JoystickID *gamepads = SDL_GetGamepads(&count);
    const SDL_GamepadType type = count ? SDL_GetGamepadTypeForID(gamepads[0]) : SDL_GAMEPAD_TYPE_STANDARD;
    SDL_free(gamepads);
    return type;
}

static const char *GetStartName(SDL_GamepadType type)
{
    return type == SDL_GAMEPAD_TYPE_PS4 || type == SDL_GAMEPAD_TYPE_PS5 ? "Options" : type == SDL_GAMEPAD_TYPE_XBOXONE ? "Menu" : 0;
}

static const char *GetBackName(SDL_GamepadType type)
{
    switch (type) {
    case SDL_GAMEPAD_TYPE_PS3:
        return "Select";
    case SDL_GAMEPAD_TYPE_PS4:
        return "Share";
    case SDL_GAMEPAD_TYPE_PS5:
        return "Create";
    case SDL_GAMEPAD_TYPE_XBOXONE:
        return "View";
    default:
        return 0;
    }
}

static void GetButtonName(SDL_GamepadType type, int code, char *name, int size)
{
    static const char *const labels[] = {0, "A", "B", "X", "Y", "×", "○", "□", "△"};
    static const char *const names[] = {"South", "East", "West", "North", "Back", "Guide", "Start", "L3", "R3", "L1", "R1", "Up", "Down",
        "Left", "Right", "Extra 1", "R4", "L4", "R5", "L5", "Touchpad"};
    const SDL_GamepadButtonLabel label = SDL_GetGamepadButtonLabelForType(type, code - 1);
    const int isXbox = type == SDL_GAMEPAD_TYPE_XBOX360 || type == SDL_GAMEPAD_TYPE_XBOXONE;
    if (code >= PLATFORM_FIRST_TRIGGER)
        SDL_strlcpy(name, code == PLATFORM_FIRST_TRIGGER ? (isXbox ? "LT" : "L2") : isXbox ? "RT" : "R2", size);
    else if (isXbox && (code - 1 == SDL_GAMEPAD_BUTTON_LEFT_SHOULDER || code - 1 == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER))
        SDL_strlcpy(name, code - 1 == SDL_GAMEPAD_BUTTON_LEFT_SHOULDER ? "LB" : "RB", size);
    else if (code - 1 == SDL_GAMEPAD_BUTTON_START && GetStartName(type))
        SDL_strlcpy(name, GetStartName(type), size);
    else if (code - 1 == SDL_GAMEPAD_BUTTON_BACK && GetBackName(type))
        SDL_strlcpy(name, GetBackName(type), size);
    else if (label > 0 && label < SDL_arraysize(labels))
        SDL_strlcpy(name, labels[label], size);
    else if (code <= (int)SDL_arraysize(names))
        SDL_strlcpy(name, names[code - 1], size);
    else
        SDL_snprintf(name, size, "%d", code);
}

void Platform_GetInputName(PlatformDevice device, int code, char *name, int size)
{
    if (!code)
        SDL_strlcpy(name, "-", size);
    else if (device == PLATFORM_DEVICE_GAMEPAD)
        GetButtonName(GetGamepadType(), code, name, size);
    else
        GetKeyName(code, name, size);
}

// Names of buttons in the game

static int s_LabelChange;
static int s_IsMouseUsed = 1;

void Input_NoteDevice(int isMouse)
{
    if (s_IsMouseUsed != isMouse)
        s_LabelChange++;
    s_IsMouseUsed = isMouse;
}

int Platform_GetLabelChange(void)
{
    return s_LabelChange + Settings_GetVersion() * 1024 + (int)Platform_GetDevice() * 512;
}

// The first one with that meaning, or 0
static int FindCode(uint32_t button, SettingId first)
{
    int i;
    for (i = 0; i < INPUT_FAST; i++) {
        const uint32_t bit = first == SETTING_KEYS ? s_Bits[i] : PutConfirm(s_Bits[i], Settings_Get(SETTING_SWAPS_CONFIRM));
        if (Settings_Get(first + i) && bit == button)
            return Settings_Get(first + i);
    }
    return 0;
}

PlatformDevice Platform_GetButtonLabel(uint32_t button, char *name, int size)
{
    const int kind = Settings_Get(SETTING_SYMBOLS);
    const int isGamepad = kind == SYMBOLS_AUTOMATIC ? Platform_GetDevice() == PLATFORM_DEVICE_GAMEPAD : kind != SYMBOLS_KEYBOARD;
    const int isMouse = !isGamepad && s_IsMouseUsed;
    SDL_GamepadType type = SDL_GAMEPAD_TYPE_XBOXONE;
    if (isMouse && (button == PAD_CIRCLE || button == PAD_CROSS)) {
        SDL_strlcpy(name, button == PAD_CIRCLE ? "Left Click" : "Right Click", size);
    } else if (!isGamepad) {
        Platform_GetInputName(PLATFORM_DEVICE_KEYBOARD, FindCode(button, SETTING_KEYS), name, size);
    } else {
        const int code = FindCode(button, SETTING_BUTTONS);
        if (kind == SYMBOLS_PLAYSTATION)
            type = SDL_GAMEPAD_TYPE_PS4;
        else if (kind == SYMBOLS_AUTOMATIC && Platform_GetDevice() == PLATFORM_DEVICE_GAMEPAD)
            type = GetGamepadType();
        if (code)
            GetButtonName(type, code, name, size);
        else
            SDL_strlcpy(name, "-", size);
    }
    return isGamepad ? PLATFORM_DEVICE_GAMEPAD : PLATFORM_DEVICE_KEYBOARD;
}
