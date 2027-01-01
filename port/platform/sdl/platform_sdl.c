// Desktop computers: window, keyboard, gamepad and clock through SDL3.
#include "../platform.h"
#include "gamepad_extras.h"
#include "haptics.h"
#include "input.h"
#include "input_method.h"
#include "graphics_sdl.h"
#include "sound_device.h"
#include "system_sdl.h"
#include "window.h"
#include "../../dialog/small_picture.h"
#include "../../psp/hardware.h"
#include "../../settings.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#ifdef __APPLE__
#include <CoreFoundation/CoreFoundation.h>
#endif
#include <stdlib.h>
#include <string.h>

#define MOST_ARGUMENTS 32
#define PICTURE_WIDTH 480
#define PICTURE_HEIGHT 272
// The game looks at the buttons every second frame, so a quick tap has to last a little longer than it did.
#define TAP_FRAMES 3
// The game looks at the buttons every second frame and has to see one released before it is pressed again.
#define WHEEL_FRAMES 5
#define MOST_WHEEL 6
#define MAX_TEXT 256
#define MOST_MESSAGE 1024
#define LINE_COLUMNS 78
// About the size of a name on the PSP's screen
#define TYPING_WIDTH 72
#define TYPING_HEIGHT 18
#define STICK_MOVED 16000
#define STICK_WAY 32767
#define SAMPLE_RATE 44100
#define SOUND_FRAME 4
// Sound that waits is sound that comes late, but the next piece only arrives with the next frame. In sample pairs.
#define WANTED_QUEUE (SAMPLE_RATE / 25)
#define LOOK_LENGTH 150
// A finger from one side of a touchpad to the other moves the pointer or turns the camera this far.
#define TOUCHPAD_WAY 700
#define TOUCHPAD_LOOK 1500
// The camera turns a little further than the hands, as if the mouse moved this much for every degree.
#define MOTION_LOOK 15
#define LEAST_QUEUE (SAMPLE_RATE / 200)
#define LONGEST_QUEUE (SAMPLE_RATE / 10)
#define DEVICE_PIECE "512"
// Nobody hears a change of speed this small.
#define MOST_SPEED_CHANGE 0.005f

static char **s_Arguments;
static int s_StartsAgain;
static int s_ArgumentCount;
static SDL_Window *s_Window;
static SDL_Renderer *s_Renderer;
static SDL_Texture *s_Texture;
static const GraphicsDevice *s_Graphics;
static int s_IsWindowOld;
static SDL_Gamepad *s_Gamepad;
static PlatformDevice s_Device;
// The way of the mouse for the camera, and when the game asked for it last
static float s_LookX, s_LookY;
// The same for the touchpad and for turning the gamepad
static float s_HandX, s_HandY;
static Uint64 s_LookTime;
static int s_IsMouseCaught;
// The touchpad moves the pointer: how far since the last frame, and where it was put
static int s_IsPointing;
static float s_FingerX, s_FingerY;
static float s_PutX, s_PutY;
static PlatformTyping s_Typing;
static int s_TypingX, s_TypingY;
// What the input method has not finished yet, and what waits to be read
static int s_IsComposing;
static char s_Text[MAX_TEXT];
static uint32_t s_Tapped;
static int s_TapFramesLeft;
static int s_IsClicked;
static int s_Clicks;
static float s_Wheel;
static int s_WheelFramesLeft;
static SDL_AudioStream *s_Audio;
static int s_SoundDevice;
static float s_Volume = 1;
static const uint8_t s_Silence[2048 * SOUND_FRAME];
static uint32_t s_Picture[PICTURE_WIDTH * PICTURE_HEIGHT];
static int s_IsPictureNew;
static int s_PictureCount;
static int s_PictureStep;
static int s_FramesLeft = -1;
static char s_Dropped[1024];
static int s_DrawableWidth = WINDOW_START_WIDTH, s_DrawableHeight = WINDOW_START_HEIGHT;

int main(int argc, char **argv)
{
    return Port_Main(argc, argv);
}

// Shows finished pictures from memory, for the software renderer.
static void OpenSimpleRenderer(void)
{
    if (s_Renderer)
        return;
    // A window has either this or the surface the installation draws on.
    SDL_DestroyWindowSurface(s_Window);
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
    SDL_DestroyWindowSurface(s_Window);
    s_Graphics = GraphicsSdl_Open(&s_Window, options);
    if (!s_Graphics)
        OpenSimpleRenderer();
    return s_Graphics;
}

// Without a sound device the game runs on in silence.
static void OpenSound(void)
{
    const SDL_AudioSpec sound = {SDL_AUDIO_S16, 2, SAMPLE_RATE};
    s_SoundDevice = Settings_Get(SETTING_SOUND_DEVICE);
    s_Volume = 1;
    if (s_Audio)
        SDL_DestroyAudioStream(s_Audio);
    s_Audio = SDL_OpenAudioDeviceStream(Sound_FindDevice(s_SoundDevice), &sound, 0, 0);
    if (s_Audio)
        SDL_ResumeAudioStreamDevice(s_Audio);
}

static void StartAgain(void)
{
    const char *arguments[MOST_ARGUMENTS + 1];
    int count = 0;
    int i;
    for (i = 0; i < s_ArgumentCount && count < MOST_ARGUMENTS; i++) {
        if (!strcmp(s_Arguments[i], "--language") || !strcmp(s_Arguments[i], "--install") || !strcmp(s_Arguments[i], "--english") ||
            !strcmp(s_Arguments[i], "--english-options"))
            i++;
        // A disc image that was dropped on the program is already installed.
        else if (i != 1 || s_ArgumentCount != 2)
            arguments[count++] = s_Arguments[i];
    }
    arguments[count] = 0;
    if (!SDL_CreateProcess(arguments, false))
        Platform_Log(SDL_GetError());
}

// The game's threads do not own the window, so the main one has to close it first.
int Platform_Restart(void)
{
    SDL_Event event = {SDL_EVENT_QUIT};
    s_StartsAgain = SDL_PushEvent(&event);
    return s_StartsAgain;
}

#ifdef __APPLE__
#define FIRST_FILE_TRIES 20

// A file that was dropped on the app is not an argument there. The system sends it right after the start.
static void TakeFirstFile(void)
{
    SDL_Event event;
    int i;
    for (i = 0; i < FIRST_FILE_TRIES && !s_Dropped[0]; i++) {
        SDL_PumpEvents();
        while (SDL_PeepEvents(&event, 1, SDL_GETEVENT, SDL_EVENT_DROP_FILE, SDL_EVENT_DROP_FILE) > 0)
            SDL_strlcpy(s_Dropped, event.drop.data, sizeof(s_Dropped));
        SDL_Delay(10);
    }
}
#endif

int Platform_Init(int argc, char **argv)
{
    int i;
    System_StartLog();
#ifdef CCC_PLAYER_FILES
    System_WritePlayerFiles();
#endif
    s_ArgumentCount = argc;
    s_Arguments = argv;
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
    s_Window = SDL_CreateWindow("Fate/Extra CCC", WINDOW_START_WIDTH, WINDOW_START_HEIGHT, WINDOW_FLAGS);
    if (!s_Window) {
        Platform_Log(SDL_GetError());
        return 0;
    }
    Window_SetOwnIcon(s_Window);
#ifdef __APPLE__
    TakeFirstFile();
#endif
    OpenSound();
    return 1;
}

void Platform_Shutdown(void)
{
    InputMethod_Stop();
    GraphicsSdl_Close();
    Haptics_Close();
    GamepadExtras_Close();
    SDL_Quit();
    if (s_StartsAgain)
        StartAgain();
}

void Platform_SetIcon(const uint32_t *pixels, int size)
{
    Window_SetIcon(s_Window, pixels, size);
}

void Platform_Log(const char *text)
{
    SDL_Log("%s", text);
}

// Not every system breaks long lines in its message boxes.
static const char *BreakLines(const char *text)
{
    static char broken[MOST_MESSAGE];
    int column = 0;
    int space = -1;
    int i;
    SDL_strlcpy(broken, text, sizeof(broken));
    for (i = 0; broken[i]; i++) {
        const unsigned char letter = broken[i];
        // Japanese letters are two columns wide and three bytes long.
        column += letter < 0x80 ? 1 : letter >= 0xC0 ? 2 : 0;
        if (letter == '\n') {
            column = 0;
            space = -1;
        } else if (letter == ' ') {
            space = i;
        }
        if (column > LINE_COLUMNS && space >= 0) {
            broken[space] = '\n';
            column = i - space;
            space = -1;
        }
    }
    return broken;
}

static void ShowError(const char *text)
{
#ifdef __APPLE__
    // SDL's would wait for the first thread here, which may be waiting for this one.
    const CFStringRef message = CFStringCreateWithCString(0, text, kCFStringEncodingUTF8);
    CFOptionFlags answer;
    if (!SDL_IsMainThread()) {
        CFUserNotificationDisplayAlert(0, kCFUserNotificationStopAlertLevel, 0, 0, 0, CFSTR("Fate/Extra CCC"), message, 0, 0, 0, &answer);
        return;
    }
#endif
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Fate/Extra CCC", BreakLines(text), 0);
}

void Platform_Fatal(const char *text)
{
    Platform_Log(text);
    if (s_FramesLeft < 0)
        ShowError(text);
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

int Platform_IsHandheld(void)
{
    // Steam says so to every game.
    const char *deck = SDL_getenv("SteamDeck");
    return deck && !SDL_strcmp(deck, "1");
}

int Platform_GetMonitorSize(int *width, int *height)
{
    const SDL_DisplayMode *mode = SDL_GetDesktopDisplayMode(s_Window ? SDL_GetDisplayForWindow(s_Window) : SDL_GetPrimaryDisplay());
    *width = mode ? mode->w : 0;
    *height = mode ? mode->h : 0;
    return mode != 0;
}

int Platform_AskForFile(const char *label, PlatformFileKind kind, char *path, int size)
{
    static const char *const endings[] = {"iso", "bin;elf;prx", "zip", "zip"};
    const SDL_DialogFileFilter filters[] = {{label, endings[kind]}, {"*", "*"}};
    FileChoice choice = {{0}, path, size};
    *path = 0;
    // Nobody is there to answer in an automatic run.
    if (s_FramesLeft >= 0)
        return 0;
    SDL_ShowOpenFileDialog(TakeFile, &choice, s_Window, filters, 2, 0, 0);
    while (!SDL_GetAtomicInt(&choice.done)) {
        SDL_PumpEvents();
        SDL_Delay(10);
    }
    SDL_FlushEvent(SDL_EVENT_QUIT);
    return *path != 0;
}

int Platform_TakeDropped(char *path, int size)
{
    if (!s_Dropped[0])
        return 0;
    SDL_strlcpy(path, s_Dropped, size);
    s_Dropped[0] = 0;
    return 1;
}

void Platform_ShowWindow(const uint32_t *pixels, int width, int height)
{
    SDL_Surface *window = SDL_GetWindowSurface(s_Window);
    SDL_Surface *picture = SDL_CreateSurfaceFrom(width, height, SDL_PIXELFORMAT_XBGR8888, (void *)pixels, width * 4);
    if (window && picture) {
        SDL_BlitSurface(picture, 0, window, 0);
        SDL_UpdateWindowSurface(s_Window);
    }
    SDL_DestroySurface(picture);
}

static void TakeSmallPicture(void)
{
    int width = PICTURE_WIDTH;
    int height = PICTURE_HEIGHT;
    uint32_t *shown = s_Graphics ? GraphicsSdl_ReadShown(&width, &height) : 0;
    if (shown || !s_Graphics)
        SmallPicture_Take(shown ? shown : s_Picture, width, height);
    SDL_free(shown);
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

// Asked for on the thread of the game. Only the thread of the window may read the picture.
static int s_WantsPicture;

void Platform_TakePicture(void)
{
    s_WantsPicture = 1;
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
    int marginX, marginY;
    Hardware_GetMargins(&marginX, &marginY);
    return GraphicsSdl_FitPicture(width, height, (float)(PICTURE_WIDTH + 2 * marginX), (float)(PICTURE_HEIGHT + 2 * marginY));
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
            InputMethod_Start(s_Window, s_Typing);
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

// On the screen for names Tab chooses the usual ones.
static uint32_t GetKeyButtons(SDL_Scancode key)
{
    if (!IsButton(key))
        return 0;
    return s_Typing && key == SDL_SCANCODE_TAB ? PAD_SELECT : Input_GetKeyButtons(key);
}

static void HandleKey(const SDL_KeyboardEvent *key)
{
    s_Device = PLATFORM_DEVICE_KEYBOARD;
    Input_NoteDevice(0);
    if (s_Typing && !s_IsComposing && !(key->mod & SDL_KMOD_ALT)) {
        if (key->scancode == SDL_SCANCODE_BACKSPACE)
            AddText("\b");
        else if (!key->repeat && (key->scancode == SDL_SCANCODE_RETURN || key->scancode == SDL_SCANCODE_KP_ENTER))
            AddText("\n");
    }
    if (key->repeat)
        return;
    if (!s_Typing)
        Input_NoteKey(key->scancode);
    if (!(key->mod & SDL_KMOD_ALT))
        Tap(GetKeyButtons(key->scancode));
    if (key->scancode == SDL_SCANCODE_F11 || (key->scancode == SDL_SCANCODE_RETURN && key->mod & SDL_KMOD_ALT))
        Window_Toggle();
    else if (key->scancode == SDL_SCANCODE_F12)
        SaveNewPicture();
}

static void UpdateSound(void)
{
    const float part = Settings_Get(SETTING_VOLUME) / 10.0f;
    const int isQuiet = Settings_Get(SETTING_IS_QUIET_BEHIND) && SDL_GetKeyboardFocus() != s_Window;
    // Ears hear steps of the square as even ones.
    const float wanted = isQuiet ? 0 : part * part;
    if (s_SoundDevice != Settings_Get(SETTING_SOUND_DEVICE))
        OpenSound();
    if (s_Audio && wanted != s_Volume)
        SDL_SetAudioStreamGain(s_Audio, wanted);
    s_Volume = wanted;
}

int Platform_WantsPause(void)
{
    return Settings_Get(SETTING_WAITS_BEHIND) && SDL_GetKeyboardFocus() != s_Window;
}

// Only the thread of the window may do this. A menu or a scene stops asking, and the pointer comes back where it was.
static void CatchMouse(void)
{
    const int wants = s_LookTime && SDL_GetTicks() - s_LookTime < LOOK_LENGTH && SDL_GetKeyboardFocus() == s_Window &&
        s_Device == PLATFORM_DEVICE_KEYBOARD && Settings_Get(SETTING_CAMERA) == CAMERA_CONTROL_STICK_AND_MOUSE;
    if (wants == s_IsMouseCaught)
        return;
    SDL_SetWindowRelativeMouseMode(s_Window, wants);
    s_IsMouseCaught = wants;
    s_LookX = s_LookY = 0;
}

static int IsLooking(void)
{
    return s_LookTime && SDL_GetTicks() - s_LookTime < LOOK_LENGTH && Settings_Get(SETTING_CAMERA) != CAMERA_CONTROL_BUTTONS;
}

static void MovePointer(void)
{
    float x, y;
    int width, height;
    if (!s_FingerX && !s_FingerY)
        return;
    SDL_GetWindowSize(s_Window, &width, &height);
    SDL_GetMouseState(&x, &y);
    s_PutX = SDL_clamp(x + s_FingerX, 0, (float)width - 1);
    s_PutY = SDL_clamp(y + s_FingerY, 0, (float)height - 1);
    s_FingerX = s_FingerY = 0;
    s_IsPointing = 1;
    SDL_WarpMouseInWindow(s_Window, s_PutX, s_PutY);
}

// The system also tells when the pointer was moved by the touchpad.
static int IsMouse(const SDL_MouseMotionEvent *motion)
{
    return !s_IsPointing || SDL_fabsf(motion->x - s_PutX) > 2 || SDL_fabsf(motion->y - s_PutY) > 2;
}

static void HandleExtras(const SDL_Event *event)
{
    float x, y;
    if (SDL_GetKeyboardFocus() != s_Window)
        return;
    if (GamepadExtras_ReadFinger(event, &x, &y)) {
        s_Device = PLATFORM_DEVICE_GAMEPAD;
        if (IsLooking()) {
            s_HandX += x * TOUCHPAD_LOOK;
            s_HandY += y * TOUCHPAD_LOOK / 2;
        } else {
            s_FingerX += x * TOUCHPAD_WAY;
            s_FingerY += y * TOUCHPAD_WAY / 2;
        }
    } else if (s_Device == PLATFORM_DEVICE_GAMEPAD && IsLooking() && GamepadExtras_ReadTurn(event, &x, &y)) {
        s_HandX += x * MOTION_LOOK;
        s_HandY += y * MOTION_LOOK;
    }
}

int Platform_PumpEvents(void)
{
    SDL_Event event;
    int width, height;
    if (s_TapFramesLeft && !--s_TapFramesLeft)
        s_Tapped = s_IsClicked = 0;
    UpdateTyping();
    UpdateWheel();
    Window_Update(s_Window);
    Platform_GetDrawableSize(&width, &height);
    UpdateSound();
    while (SDL_PollEvent(&event)) {
        if (Input_Capture(&event))
            continue;
        switch (event.type) {
        case SDL_EVENT_QUIT:
            return 0;
        case SDL_EVENT_DROP_FILE:
            SDL_strlcpy(s_Dropped, event.drop.data, sizeof(s_Dropped));
            break;
        case SDL_EVENT_KEY_DOWN:
            HandleKey(&event.key);
            break;
        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            // Windows gives a window in front the keyboard of the one before it.
            if (s_Typing)
                InputMethod_Start(s_Window, s_Typing);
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
            if (event.gbutton.button == SDL_GAMEPAD_BUTTON_TOUCHPAD && s_IsPointing) {
                Tap(PAD_CIRCLE);
                s_IsClicked = 1;
                s_Clicks++;
            } else {
                s_IsPointing = 0;
            }
            break;
        case SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN:
        case SDL_EVENT_GAMEPAD_TOUCHPAD_MOTION:
        case SDL_EVENT_GAMEPAD_SENSOR_UPDATE:
            HandleExtras(&event);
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
            if (!IsMouse(&event.motion))
                break;
            s_IsPointing = 0;
            s_Device = PLATFORM_DEVICE_KEYBOARD;
            s_LookX += event.motion.xrel;
            s_LookY += event.motion.yrel;
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            s_Device = PLATFORM_DEVICE_KEYBOARD;
            Input_NoteDevice(1);
            Tap(GetMouseButton(event.button.button));
            s_IsClicked |= event.button.button == SDL_BUTTON_LEFT;
            s_Clicks += event.button.button == SDL_BUTTON_LEFT;
            break;
        case SDL_EVENT_GAMEPAD_ADDED:
            if (!s_Gamepad) {
                s_Gamepad = SDL_OpenGamepad(event.gdevice.which);
                GamepadExtras_Open(s_Gamepad);
            }
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            if (s_Gamepad && SDL_GetGamepadID(s_Gamepad) == event.gdevice.which) {
                Haptics_Update(0);
                SDL_CloseGamepad(s_Gamepad);
                s_Gamepad = 0;
                GamepadExtras_Open(0);
            }
            break;
        case SDL_EVENT_WINDOW_EXPOSED:
            s_IsPictureNew = 1;
            s_IsWindowOld = 1;
            break;
        }
    }
    Input_NoteGamepad(s_Gamepad);
    GamepadExtras_Update();
    Haptics_Update(s_Gamepad);
    MovePointer();
    CatchMouse();
    if (SmallPicture_IsWanted())
        TakeSmallPicture();
    if (s_WantsPicture) {
        s_WantsPicture = 0;
        SaveNewPicture();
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
        const float share = GraphicsSdl_FitPicture(PICTURE_WIDTH, PICTURE_HEIGHT, PICTURE_WIDTH, PICTURE_HEIGHT);
        const SDL_FRect place = {PICTURE_WIDTH * (1 - share) / 2, PICTURE_HEIGHT * (1 - share) / 2, PICTURE_WIDTH * share, PICTURE_HEIGHT * share};
        s_IsPictureNew = 0;
        SDL_UpdateTexture(s_Texture, 0, s_Picture, PICTURE_WIDTH * 4);
        SDL_RenderClear(s_Renderer);
        SDL_RenderTexture(s_Renderer, s_Texture, 0, &place);
        SDL_RenderPresent(s_Renderer);
    }
}

int Platform_WantsPicture(void)
{
    return 1;
}

// The software renderer has no shader for the brightness.
static void CopyPicture(const uint32_t *pixels, int count)
{
    static uint8_t table[256];
    static int tableLevel;
    const int level = Settings_Get(SETTING_BRIGHTNESS) - Settings_GetDefault(SETTING_BRIGHTNESS);
    int i;
    if (!level) {
        memcpy(s_Picture, pixels, count * sizeof(*pixels));
        return;
    }
    for (i = 0; tableLevel != level && i < 256; i++)
        table[i] = (uint8_t)(SDL_powf(i / 255.0f, Settings_GetGamma()) * 255 + 0.5f);
    tableLevel = level;
    for (i = 0; i < count; i++) {
        const uint32_t color = pixels[i];
        s_Picture[i] = table[color & 255] | table[color >> 8 & 255] << 8 | table[color >> 16 & 255] << 16 | (color & 0xFF000000);
    }
}

void Platform_Present(const uint32_t *pixels, int width, int height)
{
    CopyPicture(pixels, width * height);
    s_IsPictureNew = 1;
    if (s_PictureStep && s_PictureCount % s_PictureStep == 0) {
        char name[32];
        SDL_snprintf(name, sizeof(name), "picture-%05d.png", s_PictureCount);
        SavePicture(name);
    }
    s_PictureCount++;
}

// macOS only tells the first thread, and the game asks too.
void Platform_GetDrawableSize(int *width, int *height)
{
    if (SDL_IsMainThread())
        SDL_GetWindowSizeInPixels(s_Window, &s_DrawableWidth, &s_DrawableHeight);
    *width = s_DrawableWidth;
    *height = s_DrawableHeight;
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

void Platform_ReadPad(PlatformPad *pad)
{
    int count;
    const bool *keys = SDL_GetKeyboardState(&count);
    int x = s_Typing ? 0 : (Input_IsKeyHeld(INPUT_STICK_RIGHT) - Input_IsKeyHeld(INPUT_STICK_LEFT)) * STICK_WAY;
    int y = s_Typing ? 0 : (Input_IsKeyHeld(INPUT_STICK_DOWN) - Input_IsKeyHeld(INPUT_STICK_UP)) * STICK_WAY;
    int i;
    pad->buttons = 0;
    pad->stickX = pad->stickY = ToStick(0);
    if (Input_IsSilent(s_Gamepad))
        return;
    for (i = 1; i < count; i++) {
        if (keys[i])
            pad->buttons |= GetKeyButtons(i);
    }
    if (SDL_GetModState() & SDL_KMOD_ALT)
        pad->buttons &= ~PAD_START;
    pad->buttons |= s_Tapped;
    for (i = SDL_BUTTON_LEFT; i <= SDL_BUTTON_RIGHT; i++) {
        if (SDL_GetMouseState(0, 0) & SDL_BUTTON_MASK(i))
            pad->buttons |= GetMouseButton(i);
    }
    if (s_Gamepad) {
        pad->buttons |= Input_GetGamepadButtons(s_Gamepad);
        if (!x && !y) {
            x = SDL_GetGamepadAxis(s_Gamepad, SDL_GAMEPAD_AXIS_LEFTX);
            y = SDL_GetGamepadAxis(s_Gamepad, SDL_GAMEPAD_AXIS_LEFTY);
            CutDeadZone(&x, &y);
        }
    }
    pad->stickX = ToStick(x);
    pad->stickY = ToStick(y);
}

// What was counted since the last step
static void GetCounted(PlatformLook *look)
{
    memset(look, 0, sizeof(*look));
    if (Input_IsSilent(s_Gamepad))
        return;
    look->mouseX = s_HandX + (s_IsMouseCaught ? s_LookX : 0);
    look->mouseY = s_HandY + (s_IsMouseCaught ? s_LookY : 0);
}

void Platform_PeekLook(PlatformLook *look)
{
    static SDL_Event events[256];
    int count, i;
    GetCounted(look);
    if (!s_IsMouseCaught || Input_IsSilent(s_Gamepad))
        return;
    // The game's thread asks too, and macOS hands out events only to the first one.
    if (SDL_IsMainThread())
        SDL_PumpEvents();
    count = SDL_PeepEvents(events, SDL_arraysize(events), SDL_PEEKEVENT, SDL_EVENT_MOUSE_MOTION, SDL_EVENT_MOUSE_MOTION);
    for (i = 0; i < count; i++) {
        look->mouseX += events[i].motion.xrel;
        look->mouseY += events[i].motion.yrel;
    }
}

void Platform_ReadLook(PlatformLook *look)
{
    int x = 0, y = 0;
    s_LookTime = SDL_GetTicks();
    GetCounted(look);
    s_LookX = s_LookY = s_HandX = s_HandY = 0;
    if (!s_Gamepad || Input_IsSilent(s_Gamepad))
        return;
    x = SDL_GetGamepadAxis(s_Gamepad, SDL_GAMEPAD_AXIS_RIGHTX);
    y = SDL_GetGamepadAxis(s_Gamepad, SDL_GAMEPAD_AXIS_RIGHTY);
    CutDeadZone(&x, &y);
    look->stickX = (float)x / STICK_WAY;
    look->stickY = (float)y / STICK_WAY;
}

void Platform_Vibrate(float strength, int milliseconds)
{
    if (Haptics_Shake(strength, milliseconds))
        return;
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
    pointer->isThere = !s_IsMouseCaught && (s_IsPointing || s_Device == PLATFORM_DEVICE_KEYBOARD) && SDL_GetMouseFocus() == s_Window;
    pointer->isPressed = s_IsClicked || buttons & SDL_BUTTON_LMASK;
    pointer->clicks = s_Clicks;
}

int Platform_WantsFast(void)
{
    if (Input_IsSilent(s_Gamepad))
        return 0;
    // Input methods have uses of their own for Ctrl.
    return (!s_Typing && SDL_GetKeyboardFocus() == s_Window && Input_IsKeyHeld(INPUT_FAST)) || Input_IsGamepadHeld(s_Gamepad, INPUT_FAST);
}

static float GetVibration(void)
{
    return s_Device == PLATFORM_DEVICE_GAMEPAD && SDL_GetKeyboardFocus() == s_Window ? Settings_Get(SETTING_VIBRATION) / 10.0f : 0;
}

void Platform_WriteAudio(const int16_t *samples, const int16_t *effects, int frames)
{
    int queued;
    float speed;
    Haptics_Write(effects, frames, GetVibration());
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
