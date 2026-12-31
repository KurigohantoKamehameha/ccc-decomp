// Desktop computers: window, keyboard, gamepad and clock through SDL3.
#include "../platform.h"
#include "input_method.h"
#include "graphics_sdl.h"
#include "system_sdl.h"
#include "window.h"
#include "../../settings.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>
#include <string.h>

#define PICTURE_WIDTH 480
#define PICTURE_HEIGHT 272
// The game looks at the buttons every second frame, so a quick tap has to last a little longer than it did.
#define TAP_FRAMES 3
// The game looks at the buttons every second frame and has to see one released before it is pressed again.
#define WHEEL_FRAMES 5
#define MOST_WHEEL 6
#define MAX_TEXT 256
// About the size of a name on the PSP's screen
#define TYPING_WIDTH 72
#define TYPING_HEIGHT 18
#define STICK_MOVED 16000
#define TRIGGER_PULLED 16000
#define STICK_WAY 32767
#define SAMPLE_RATE 44100
#define SOUND_FRAME 4
// Sound that waits is sound that comes late, but the next piece only arrives with the next frame. In sample pairs.
#define WANTED_QUEUE (SAMPLE_RATE / 25)
#define LEAST_QUEUE (SAMPLE_RATE / 200)
#define LONGEST_QUEUE (SAMPLE_RATE / 10)
#define DEVICE_PIECE "512"
// Nobody hears a change of speed this small.
#define MOST_SPEED_CHANGE 0.005f

// The bits of a PSP button.
enum {
    PAD_SELECT = 0x0001,
    PAD_START = 0x0008,
    PAD_UP = 0x0010,
    PAD_RIGHT = 0x0020,
    PAD_DOWN = 0x0040,
    PAD_LEFT = 0x0080,
    PAD_L = 0x0100,
    PAD_R = 0x0200,
    PAD_TRIANGLE = 0x1000,
    PAD_CIRCLE = 0x2000,
    PAD_CROSS = 0x4000,
    PAD_SQUARE = 0x8000
};

typedef struct KeyMap {
    SDL_Scancode key;
    uint32_t button;
} KeyMap;

typedef struct GamepadMap {
    SDL_GamepadButton from;
    uint32_t button;
} GamepadMap;

// I, J, K and L lie like the four buttons of the PSP.
static const KeyMap s_Keys[] = {
    {SDL_SCANCODE_UP, PAD_UP},
    {SDL_SCANCODE_DOWN, PAD_DOWN},
    {SDL_SCANCODE_LEFT, PAD_LEFT},
    {SDL_SCANCODE_RIGHT, PAD_RIGHT},
    {SDL_SCANCODE_I, PAD_TRIANGLE},
    {SDL_SCANCODE_J, PAD_SQUARE},
    {SDL_SCANCODE_K, PAD_CROSS},
    {SDL_SCANCODE_L, PAD_CIRCLE},
    {SDL_SCANCODE_SPACE, PAD_CIRCLE},
    {SDL_SCANCODE_ESCAPE, PAD_CROSS},
    {SDL_SCANCODE_Q, PAD_L},
    {SDL_SCANCODE_E, PAD_R},
    {SDL_SCANCODE_RETURN, PAD_START},
    {SDL_SCANCODE_BACKSPACE, PAD_SELECT},
    {SDL_SCANCODE_TAB, PAD_SELECT},
};

static const GamepadMap s_Buttons[] = {
    {SDL_GAMEPAD_BUTTON_DPAD_UP, PAD_UP},
    {SDL_GAMEPAD_BUTTON_DPAD_DOWN, PAD_DOWN},
    {SDL_GAMEPAD_BUTTON_DPAD_LEFT, PAD_LEFT},
    {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, PAD_RIGHT},
    {SDL_GAMEPAD_BUTTON_NORTH, PAD_TRIANGLE},
    {SDL_GAMEPAD_BUTTON_WEST, PAD_SQUARE},
    {SDL_GAMEPAD_BUTTON_SOUTH, PAD_CROSS},
    {SDL_GAMEPAD_BUTTON_EAST, PAD_CIRCLE},
    {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, PAD_L},
    {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, PAD_R},
    {SDL_GAMEPAD_BUTTON_START, PAD_START},
    {SDL_GAMEPAD_BUTTON_BACK, PAD_SELECT},
};

static SDL_Window *s_Window;
static SDL_Renderer *s_Renderer;
static SDL_Texture *s_Texture;
static const GraphicsDevice *s_Graphics;
static int s_IsWindowOld;
static SDL_Gamepad *s_Gamepad;
static PlatformDevice s_Device;
static PlatformTyping s_Typing;
static int s_TypingX, s_TypingY;
// What the input method has not finished yet, and what waits to be read
static int s_IsComposing;
static char s_Text[MAX_TEXT];
static uint32_t s_Tapped;
static int s_TapFramesLeft;
static int s_IsClicked;
static float s_Wheel;
static int s_WheelFramesLeft;
static SDL_AudioStream *s_Audio;
static const uint8_t s_Silence[2048 * SOUND_FRAME];
static uint32_t s_Picture[PICTURE_WIDTH * PICTURE_HEIGHT];
static int s_IsPictureNew;
static int s_PictureCount;
static int s_PictureStep;
static int s_FramesLeft = -1;

int main(int argc, char **argv)
{
    return Port_Main(argc, argv);
}

// Shows finished pictures from memory, for the software renderer and while installing.
static void OpenSimpleRenderer(void)
{
    if (s_Renderer)
        return;
    s_Renderer = SDL_CreateRenderer(s_Window, 0);
    SDL_SetRenderLogicalPresentation(s_Renderer, PICTURE_WIDTH, PICTURE_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    s_Texture =
        SDL_CreateTexture(s_Renderer, SDL_PIXELFORMAT_XBGR8888, SDL_TEXTUREACCESS_STREAMING, PICTURE_WIDTH, PICTURE_HEIGHT);
    if (!s_Texture)
        Platform_Fatal(SDL_GetError());
    SDL_SetTextureScaleMode(s_Texture, SDL_SCALEMODE_LINEAR);
}

const GraphicsDevice *Platform_GetGraphics(GraphicsOptions *options)
{
    // A window can only belong to one of them.
    if (s_Renderer)
        SDL_DestroyRenderer(s_Renderer);
    s_Renderer = 0;
    s_Graphics = GraphicsSdl_Open(&s_Window, options);
    if (!s_Graphics)
        OpenSimpleRenderer();
    return s_Graphics;
}

int Platform_Init(int argc, char **argv)
{
    const SDL_AudioSpec sound = {SDL_AUDIO_S16, 2, SAMPLE_RATE};
    int i;
    for (i = 1; i + 1 < argc; i++) {
        if (!strcmp(argv[i], "--frames"))
            s_FramesLeft = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--pictures"))
            s_PictureStep = atoi(argv[i + 1]);
    }
    SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, DEVICE_PIECE);
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO)) {
        Platform_Log(SDL_GetError());
        return 0;
    }
    GraphicsSdl_ReadArguments(argc, argv);
    s_Window = SDL_CreateWindow("Fate/Extra CCC", WINDOW_START_WIDTH, WINDOW_START_HEIGHT, SDL_WINDOW_RESIZABLE);
    if (!s_Window) {
        Platform_Log(SDL_GetError());
        return 0;
    }
    // Without a sound device the game runs on in silence.
    s_Audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &sound, 0, 0);
    if (s_Audio)
        SDL_ResumeAudioStreamDevice(s_Audio);
    return 1;
}

void Platform_Shutdown(void)
{
    InputMethod_Stop();
    GraphicsSdl_Close();
    SDL_Quit();
}

void Platform_Log(const char *text)
{
    SDL_Log("%s", text);
}

void Platform_Fatal(const char *text)
{
    Platform_Log(text);
    if (s_FramesLeft < 0)
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Fate/Extra CCC", text, 0);
    exit(1);
}

typedef struct FileChoice {
    SDL_AtomicInt done;
    char *path;
    int size;
} FileChoice;

// May run on another thread, so the path is complete before `done` says so.
static void SDLCALL TakeFile(void *data, const char *const *files, int filter)
{
    FileChoice *choice = data;
    (void)filter;
    if (!files)
        Platform_Log(SDL_GetError());
    else if (files[0])
        SDL_strlcpy(choice->path, files[0], choice->size);
    SDL_SetAtomicInt(&choice->done, 1);
}

int Platform_AskForFile(const char *text, char *path, int size)
{
    static const SDL_DialogFileFilter filters[] = {{"Disc image (*.iso)", "iso"}, {"All files", "*"}};
    static const SDL_MessageBoxButtonData buttons[] = {{SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Quit"},
        {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Choose image..."}};
    SDL_MessageBoxData box = {SDL_MESSAGEBOX_INFORMATION, 0, "Fate/Extra CCC", 0, 2, buttons, 0};
    FileChoice choice = {{0}, path, size};
    int button = 0;
    *path = 0;
    // Nobody is there to answer in an automatic run.
    if (s_FramesLeft >= 0) {
        Platform_Log(text);
        return 0;
    }
    box.window = s_Window;
    box.message = text;
    if (!SDL_ShowMessageBox(&box, &button) || button != 1)
        return 0;
    SDL_ShowOpenFileDialog(TakeFile, &choice, s_Window, filters, 2, 0, 0);
    while (!SDL_GetAtomicInt(&choice.done)) {
        SDL_PumpEvents();
        SDL_Delay(10);
    }
    SDL_FlushEvent(SDL_EVENT_QUIT);
    return *path != 0;
}

int Platform_ShowProgress(const char *text, int percent)
{
    const SDL_FRect frame = {90, 140, 300, 14};
    const SDL_FRect bar = {92, 142, 296 * percent / 100.0f, 10};
    SDL_Event event;
    OpenSimpleRenderer();
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT)
            return 0;
    }
    SDL_SetRenderDrawColor(s_Renderer, 0, 0, 0, 255);
    SDL_RenderClear(s_Renderer);
    SDL_SetRenderDrawColor(s_Renderer, 90, 220, 200, 255);
    SDL_RenderDebugText(s_Renderer, 90, 120, text);
    SDL_RenderDebugTextFormat(s_Renderer, 362, 120, "%d%%", percent);
    SDL_RenderRect(s_Renderer, &frame);
    SDL_RenderFillRect(s_Renderer, &bar);
    SDL_SetRenderDrawColor(s_Renderer, 0, 0, 0, 255);
    SDL_RenderPresent(s_Renderer);
    return 1;
}

static void SavePicture(const char *path)
{
    SDL_Surface *surface;
    int width = PICTURE_WIDTH;
    int height = PICTURE_HEIGHT;
    uint32_t *shown = s_Graphics ? GraphicsSdl_ReadShown(&width, &height) : 0;
    if (s_Graphics && !shown)
        return;
    surface = SDL_CreateSurfaceFrom(width, height, SDL_PIXELFORMAT_XBGR8888, shown ? shown : s_Picture, width * 4);
    if (!SDL_SavePNG(surface, path))
        Platform_Log(SDL_GetError());
    SDL_DestroySurface(surface);
    SDL_free(shown);
}

// Never overwrites one the player already has.
static void SaveNewPicture(void)
{
    char name[32];
    char path[1024];
    int number = 0;
    do {
        SDL_snprintf(name, sizeof(name), "picture-%05d.png", ++number);
        System_GetPath(path, sizeof(path), PLATFORM_FOLDER_PICTURES, name);
    } while (SDL_GetPathInfo(path, 0));
    System_MakeParentFolder(path);
    SavePicture(path);
}

static void Tap(uint32_t button)
{
    s_Tapped |= button;
    s_TapFramesLeft = TAP_FRAMES;
}

static void AddText(const char *text)
{
    if (SDL_strlen(s_Text) + SDL_strlen(text) < sizeof(s_Text))
        SDL_strlcat(s_Text, text, sizeof(s_Text));
}

void Platform_SetTyping(PlatformTyping typing, int x, int y)
{
    s_TypingX = x;
    s_TypingY = y;
    if (s_Typing == typing)
        return;
    s_Typing = typing;
    s_IsComposing = 0;
    s_Text[0] = 0;
}

static float GetWindowScale(int width, int height)
{
    return SDL_min((float)width / PICTURE_WIDTH, (float)height / PICTURE_HEIGHT);
}

// Only the thread of the window may do this.
static void UpdateTyping(void)
{
    static PlatformTyping now;
    static SDL_Rect place;
    SDL_Rect wanted = {0, 0, TYPING_WIDTH, TYPING_HEIGHT};
    int width, height;
    float scale;
    if (now != s_Typing) {
        if (now)
            InputMethod_Stop();
        if (s_Typing && SDL_StartTextInput(s_Window))
            InputMethod_Start(s_Window, s_Typing == PLATFORM_TYPING_JAPANESE);
        else
            SDL_StopTextInput(s_Window);
        now = s_Typing;
        place.w = 0;
    }
    if (!now)
        return;
    SDL_GetWindowSize(s_Window, &width, &height);
    scale = GetWindowScale(width, height);
    wanted.x = (int)((width - PICTURE_WIDTH * scale) / 2 + s_TypingX * scale);
    wanted.y = (int)((height - PICTURE_HEIGHT * scale) / 2 + s_TypingY * scale);
    wanted.w = (int)(TYPING_WIDTH * scale);
    wanted.h = (int)(TYPING_HEIGHT * scale);
    if (!SDL_RectsEqual(&wanted, &place))
        SDL_SetTextInputArea(s_Window, &wanted, 0);
    place = wanted;
}

int Platform_ReadText(char text[PLATFORM_TEXT_SIZE])
{
    const char *next = s_Text;
    if (!s_Text[0])
        return 0;
    SDL_StepUTF8(&next, 0);
    SDL_strlcpy(text, s_Text, next - s_Text + 1);
    SDL_memmove(s_Text, next, SDL_strlen(next) + 1);
    return 1;
}

PlatformDevice Platform_GetDevice(void)
{
    return s_Device;
}

// While the player types, only keys that write nothing are buttons.
static int IsButton(SDL_Scancode key)
{
    return !s_Typing || (!s_IsComposing && (key == SDL_SCANCODE_ESCAPE || key == SDL_SCANCODE_TAB
        || (key >= SDL_SCANCODE_RIGHT && key <= SDL_SCANCODE_UP)));
}

// Every notch of the wheel is a press up or down, one after the other.
static void UpdateWheel(void)
{
    if (s_WheelFramesLeft && --s_WheelFramesLeft)
        return;
    if (s_Wheel < 1 && s_Wheel > -1)
        return;
    Tap(s_Wheel > 0 ? PAD_UP : PAD_DOWN);
    s_Wheel += s_Wheel > 0 ? -1 : 1;
    s_WheelFramesLeft = WHEEL_FRAMES;
}

static uint32_t GetMouseButton(int button)
{
    return button == SDL_BUTTON_LEFT ? PAD_CIRCLE : button == SDL_BUTTON_RIGHT ? PAD_CROSS : 0;
}

static void HandleKey(const SDL_KeyboardEvent *key)
{
    unsigned int i;
    s_Device = PLATFORM_DEVICE_KEYBOARD;
    if (s_Typing && !s_IsComposing && !(key->mod & SDL_KMOD_ALT)) {
        if (key->scancode == SDL_SCANCODE_BACKSPACE)
            AddText("\b");
        else if (!key->repeat && (key->scancode == SDL_SCANCODE_RETURN || key->scancode == SDL_SCANCODE_KP_ENTER))
            AddText("\n");
    }
    if (key->repeat)
        return;
    for (i = 0; i < SDL_arraysize(s_Keys); i++) {
        if (key->scancode == s_Keys[i].key && IsButton(key->scancode) && !(key->mod & SDL_KMOD_ALT))
            Tap(s_Keys[i].button);
    }
    if (key->scancode == SDL_SCANCODE_F11 || (key->scancode == SDL_SCANCODE_RETURN && key->mod & SDL_KMOD_ALT))
        Window_Toggle();
    else if (key->scancode == SDL_SCANCODE_F12)
        SaveNewPicture();
}

static void UpdateVolume(void)
{
    static float now = 1;
    const float part = Settings_Get(SETTING_VOLUME) / 10.0f;
    const int isQuiet = Settings_Get(SETTING_IS_QUIET_BEHIND) && SDL_GetKeyboardFocus() != s_Window;
    // Ears hear steps of the square as even ones.
    const float wanted = isQuiet ? 0 : part * part;
    if (s_Audio && wanted != now)
        SDL_SetAudioStreamGain(s_Audio, wanted);
    now = wanted;
}

int Platform_WantsPause(void)
{
    return Settings_Get(SETTING_WAITS_BEHIND) && SDL_GetKeyboardFocus() != s_Window;
}

int Platform_PumpEvents(void)
{
    SDL_Event event;
    if (s_TapFramesLeft && !--s_TapFramesLeft)
        s_Tapped = s_IsClicked = 0;
    UpdateTyping();
    UpdateWheel();
    Window_Update(s_Window);
    UpdateVolume();
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_EVENT_QUIT:
            return 0;
        case SDL_EVENT_KEY_DOWN:
            HandleKey(&event.key);
            break;
        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            // Windows gives a window in front the keyboard of the one before it.
            if (s_Typing)
                InputMethod_Start(s_Window, s_Typing == PLATFORM_TYPING_JAPANESE);
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            InputMethod_Stop();
            break;
        case SDL_EVENT_TEXT_INPUT:
            s_IsComposing = 0;
            AddText(event.text.text);
            break;
        case SDL_EVENT_TEXT_EDITING:
            s_IsComposing = event.edit.text && event.edit.text[0];
            break;
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
            s_Device = PLATFORM_DEVICE_GAMEPAD;
            break;
        case SDL_EVENT_GAMEPAD_AXIS_MOTION:
            if (SDL_abs(event.gaxis.value) > STICK_MOVED)
                s_Device = PLATFORM_DEVICE_GAMEPAD;
            break;
        case SDL_EVENT_MOUSE_WHEEL:
            s_Device = PLATFORM_DEVICE_KEYBOARD;
            s_Wheel = SDL_clamp(s_Wheel + event.wheel.y, -MOST_WHEEL, MOST_WHEEL);
            break;
        case SDL_EVENT_MOUSE_MOTION:
            s_Device = PLATFORM_DEVICE_KEYBOARD;
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            s_Device = PLATFORM_DEVICE_KEYBOARD;
            Tap(GetMouseButton(event.button.button));
            s_IsClicked |= event.button.button == SDL_BUTTON_LEFT;
            break;
        case SDL_EVENT_GAMEPAD_ADDED:
            if (!s_Gamepad)
                s_Gamepad = SDL_OpenGamepad(event.gdevice.which);
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            if (s_Gamepad && SDL_GetGamepadID(s_Gamepad) == event.gdevice.which) {
                SDL_CloseGamepad(s_Gamepad);
                s_Gamepad = 0;
            }
            break;
        case SDL_EVENT_WINDOW_EXPOSED:
            s_IsPictureNew = 1;
            s_IsWindowOld = 1;
            break;
        }
    }
    if (s_FramesLeft > 0)
        s_FramesLeft--;
    return s_FramesLeft != 0;
}

// Windows belong to the first thread of a program, so the picture is shown here and not where the game finishes it.
void Platform_UpdatePicture(void)
{
    if (s_Graphics) {
        GraphicsSdl_Update(s_IsWindowOld);
        s_IsWindowOld = 0;
    } else if (s_IsPictureNew) {
        s_IsPictureNew = 0;
        SDL_UpdateTexture(s_Texture, 0, s_Picture, PICTURE_WIDTH * 4);
        SDL_RenderClear(s_Renderer);
        SDL_RenderTexture(s_Renderer, s_Texture, 0, 0);
        SDL_RenderPresent(s_Renderer);
    }
}

int Platform_WantsPicture(void)
{
    return 1;
}

void Platform_Present(const uint32_t *pixels, int width, int height)
{
    memcpy(s_Picture, pixels, width * height * sizeof(*pixels));
    s_IsPictureNew = 1;
    if (s_PictureStep && s_PictureCount % s_PictureStep == 0) {
        char name[32];
        SDL_snprintf(name, sizeof(name), "picture-%05d.png", s_PictureCount);
        SavePicture(name);
    }
    s_PictureCount++;
}

void Platform_GetDrawableSize(int *width, int *height)
{
    SDL_GetWindowSizeInPixels(s_Window, width, height);
}

static uint8_t ToStick(int value)
{
    value = (value >> 8) + 128;
    return value < 0 ? 0 : value > 255 ? 255 : value;
}

// Worn sticks do not come back to the middle. What is left of the way still reaches from nothing to everything.
static void CutDeadZone(int *x, int *y)
{
    const float zone = Settings_Get(SETTING_DEAD_ZONE) / 100.0f * STICK_WAY;
    const float length = SDL_sqrtf((float)*x * *x + (float)*y * *y);
    const float part = length > zone ? (length - zone) / (STICK_WAY - zone) / length * STICK_WAY : 0;
    *x = (int)(*x * part);
    *y = (int)(*y * part);
}

static uint32_t GetGamepadButtons(void)
{
    uint32_t buttons = 0;
    unsigned int i;
    for (i = 0; i < SDL_arraysize(s_Buttons); i++) {
        if (SDL_GetGamepadButton(s_Gamepad, s_Buttons[i].from))
            buttons |= s_Buttons[i].button;
    }
    if (Settings_Get(SETTING_SWAPS_CONFIRM)) {
        const uint32_t both = PAD_CIRCLE | PAD_CROSS;
        const uint32_t held = buttons & both;
        if (held && held != both)
            buttons ^= both;
    }
    return buttons;
}

void Platform_ReadPad(PlatformPad *pad)
{
    const bool *keys = SDL_GetKeyboardState(0);
    int x = s_Typing ? 0 : (keys[SDL_SCANCODE_D] - keys[SDL_SCANCODE_A]) * 32767;
    int y = s_Typing ? 0 : (keys[SDL_SCANCODE_S] - keys[SDL_SCANCODE_W]) * 32767;
    unsigned int i;
    pad->buttons = 0;
    for (i = 0; i < SDL_arraysize(s_Keys); i++) {
        if (keys[s_Keys[i].key] && IsButton(s_Keys[i].key))
            pad->buttons |= s_Keys[i].button;
    }
    if (SDL_GetModState() & SDL_KMOD_ALT)
        pad->buttons &= ~PAD_START;
    pad->buttons |= s_Tapped;
    for (i = SDL_BUTTON_LEFT; i <= SDL_BUTTON_RIGHT; i++) {
        if (SDL_GetMouseState(0, 0) & SDL_BUTTON_MASK(i))
            pad->buttons |= GetMouseButton(i);
    }
    if (s_Gamepad) {
        pad->buttons |= GetGamepadButtons();
        if (!x && !y) {
            x = SDL_GetGamepadAxis(s_Gamepad, SDL_GAMEPAD_AXIS_LEFTX);
            y = SDL_GetGamepadAxis(s_Gamepad, SDL_GAMEPAD_AXIS_LEFTY);
            CutDeadZone(&x, &y);
        }
    }
    pad->stickX = ToStick(x);
    pad->stickY = ToStick(y);
}

void Platform_Vibrate(float strength, int milliseconds)
{
    strength *= Settings_Get(SETTING_VIBRATION) / 10.0f;
    if (s_Gamepad && strength > 0 && s_Device == PLATFORM_DEVICE_GAMEPAD)
        SDL_RumbleGamepad(s_Gamepad, (Uint16)(strength * 0xFFFF), (Uint16)(strength * strength * 0xFFFF), milliseconds);
}

void Platform_GetPointer(PlatformPointer *pointer)
{
    int width, height;
    float x, y, scale;
    const SDL_MouseButtonFlags buttons = SDL_GetMouseState(&x, &y);
    SDL_GetWindowSize(s_Window, &width, &height);
    scale = GetWindowScale(width, height);
    pointer->x = (x - (width - PICTURE_WIDTH * scale) / 2) / scale;
    pointer->y = (y - (height - PICTURE_HEIGHT * scale) / 2) / scale;
    pointer->isThere = s_Device == PLATFORM_DEVICE_KEYBOARD && SDL_GetMouseFocus() == s_Window;
    pointer->isPressed = s_IsClicked || buttons & SDL_BUTTON_LMASK;
}

int Platform_WantsFast(void)
{
    // Input methods have uses of their own for Ctrl.
    return (!s_Typing && SDL_GetKeyboardFocus() == s_Window && SDL_GetModState() & SDL_KMOD_CTRL) ||
        (s_Gamepad && SDL_GetGamepadAxis(s_Gamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > TRIGGER_PULLED);
}

void Platform_WriteAudio(const int16_t *samples, int frames)
{
    int queued;
    float speed;
    if (!s_Audio)
        return;
    queued = SDL_GetAudioStreamQueued(s_Audio) / SOUND_FRAME;
    // After a pause a lot comes at once. Only its end is still of use.
    if (queued + frames > LONGEST_QUEUE) {
        int kept = SDL_clamp(WANTED_QUEUE - queued, 0, frames);
        samples += (frames - kept) * 2;
        frames = kept;
    }
    if (queued < LEAST_QUEUE && queued + frames < WANTED_QUEUE)
        SDL_PutAudioStreamData(s_Audio, s_Silence, (WANTED_QUEUE - queued - frames) * SOUND_FRAME);
    // The clocks of sound card and computer drift apart, so the sound plays a touch faster or slower to stay in step.
    speed = (float)(queued - WANTED_QUEUE) / WANTED_QUEUE * MOST_SPEED_CHANGE;
    SDL_SetAudioStreamFrequencyRatio(s_Audio, 1 + SDL_clamp(speed, -MOST_SPEED_CHANGE, MOST_SPEED_CHANGE));
    SDL_PutAudioStreamData(s_Audio, samples, frames * SOUND_FRAME);
}

uint64_t Platform_GetMicroseconds(void)
{
    return SDL_GetTicksNS() / 1000;
}

void Platform_Sleep(uint32_t microseconds)
{
    SDL_DelayPrecise((Uint64)microseconds * 1000);
}

void Platform_GetLocalDate(PlatformDate *date)
{
    SDL_Time now = 0;
    SDL_DateTime local = {0};
    SDL_GetCurrentTime(&now);
    SDL_TimeToDateTime(now, &local, true);
    date->year = local.year;
    date->month = local.month;
    date->day = local.day;
    date->hour = local.hour;
    date->minute = local.minute;
    date->second = local.second;
}
