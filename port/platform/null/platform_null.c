// A platform without window, sound or input, for tests and as the template for a new one.
// Its clock only moves when the game waits, so a run is the same every time and as fast as the machine allows.
#include "../../dialog/small_picture.h"
#include "../../settings.h"
#include "../platform.h"
#include "../graphics.h"
#include "checker.h"
#include "jump.h"
#ifdef _WIN32
#include "../sdl/graphics_sdl.h"
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PRESS_LENGTH 6
#define DRAWN_BEFORE 4

static uint64_t s_Time;
static int s_FramesLeft = -1;
static int s_Frame;
static const char *s_Presses = "";
static int s_PictureStep;
static FILE *s_Sound;
static int s_PictureCount;
static int s_IsSkipping;
static int s_DrawFrom;
static int s_PicturesFrom;
// --stick FRAME:X:Y holds the stick from that frame on.
static int s_StickFrom, s_StickX, s_StickY;
#define BUTTON_UP 0x10
#define BUTTON_DOWN 0x40
#define BUTTON_CIRCLE 0x2000
#define BUTTON_CROSS 0x4000
#define BUTTON_SELECT 1
static uint32_t s_StorySeed;
static int s_RepeatFrom;
static int s_RepeatStep;
static int s_RepeatEnd;
static uint32_t s_RepeatButton;

// --type FRAME:TEXT types the text, one character per read, with \b and \n for the keys that erase and confirm.
static int s_TypeFrom;
static const char *s_Type = "";
static int s_IsTyping;
static int s_CheckedRate;
// --fast FROM:TO holds the button for fast-forward.
static int s_FastFrom, s_FastTo;
// --do FRAME:ACTION,FRAME:ACTION presses the buttons of the port itself, by their InputAction.
static const char *s_Actions = "";
// --look FROM:TO:X:Y,... holds the right stick, in hundredths.
static const char *s_Looks = "";
static int s_LastAction;
// --point FRAME:X:Y,FRAME:X:Y:1 moves the mouse there; with 1 it also clicks.
static const char *s_Points = "";
// --window WIDTHxHEIGHT is the size of the window while installing, and --drop FRAME:FILE,FRAME:FILE drops files on it.
static int s_WindowWidth, s_WindowHeight;
// --monitor WIDTHxHEIGHT, for the question about its shape
static int s_MonitorWidth, s_MonitorHeight;
static const char *s_Drops = "";
// --newest TEXT is the answer of the web, which stays away without it.
static const char *s_Newest;

int main(int argc, char **argv)
{
    return Port_Main(argc, argv);
}

// A test starts the program again by itself.
int Platform_Restart(void)
{
    Platform_Log("restart");
    exit(0);
}

// --labels N: whose buttons are shown, a SymbolKind or 4 for the mouse
static int s_Labels = SYMBOLS_PLAYSTATION;

int Platform_Init(int argc, char **argv)
{
    int i;
    Jump_ReadArguments(argc, argv);
    Settings_Override(SETTING_RATE, 30);
#ifdef _WIN32
    Settings_Override(SETTING_RENDERER, RENDERER_SOFTWARE);
    GraphicsSdl_ReadArguments(argc, argv);
#endif
    // Its message would be in pictures that are compared; --autosave lets it save.
    Settings_Override(SETTING_AUTOSAVES, 0);
    for (i = 1; i < argc; i++) {
        s_IsSkipping |= !strcmp(argv[i], "--skip");
        if (!strcmp(argv[i], "--autosave"))
            Settings_Override(SETTING_AUTOSAVES, 1);
    }
    for (i = 1; i + 1 < argc; i++) {
        if (!strcmp(argv[i], "--frames"))
            s_FramesLeft = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--pictures"))
            s_PictureStep = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--stick"))
            sscanf(argv[i + 1], "%d:%d:%d", &s_StickFrom, &s_StickX, &s_StickY);
        else if (!strcmp(argv[i], "--window"))
            sscanf(argv[i + 1], "%dx%d", &s_WindowWidth, &s_WindowHeight);
        else if (!strcmp(argv[i], "--monitor"))
            sscanf(argv[i + 1], "%dx%d", &s_MonitorWidth, &s_MonitorHeight);
        else if (!strcmp(argv[i], "--newest"))
            s_Newest = argv[i + 1];
        else if (!strcmp(argv[i], "--drop"))
            s_Drops = argv[i + 1];
        else if (!strcmp(argv[i], "--point"))
            s_Points = argv[i + 1];
        else if (!strcmp(argv[i], "--fast"))
            sscanf(argv[i + 1], "%d:%d", &s_FastFrom, &s_FastTo);
        else if (!strcmp(argv[i], "--do"))
            s_Actions = argv[i + 1];
        else if (!strcmp(argv[i], "--look"))
            s_Looks = argv[i + 1];
        else if (!strcmp(argv[i], "--check"))
            s_CheckedRate = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--type")) {
            s_TypeFrom = atoi(argv[i + 1]);
            s_Type = strchr(argv[i + 1], ':') ? strchr(argv[i + 1], ':') + 1 : "";
        } else if (!strcmp(argv[i], "--pictures-from"))
            s_PicturesFrom = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--labels"))
            s_Labels = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--draw-from"))
            s_DrawFrom = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--sound"))
            s_Sound = fopen(argv[i + 1], "wb");
        else if (!strcmp(argv[i], "--press"))
            s_Presses = argv[i + 1];
        else if (!strcmp(argv[i], "--story-seed"))
            s_StorySeed = (uint32_t)atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--repeat"))
            sscanf(argv[i + 1], "%d:%d:%x:%d", &s_RepeatFrom, &s_RepeatStep, &s_RepeatButton, &s_RepeatEnd);
    }
    return 1;
}

// --check N plays the pictures on a card that only checks them, with N of them per second.
const GraphicsDevice *Platform_GetGraphics(GraphicsOptions *options)
{
    if (s_CheckedRate) {
        options->scale = 1;
        Settings_Override(SETTING_RATE, s_CheckedRate);
        options->isTest = 1;
        return Checker_Open();
    }
#ifdef _WIN32
    if (SDL_Init(SDL_INIT_VIDEO))
        return GraphicsSdl_Open(0, options);
#endif
    (void)options;
    return 0;
}

void Platform_Shutdown(void)
{
#ifdef _WIN32
    GraphicsSdl_Close();
#endif
    if (s_Sound)
        fclose(s_Sound);
}

void Platform_Log(const char *text)
{
    fprintf(stderr, "%s\n", text);
}

void Platform_Fatal(const char *text)
{
    Platform_Log(text);
    abort();
}

int Platform_PumpEvents(void)
{
    s_Frame++;
    if (!Jump_Update(s_Frame))
        return 0;
    if (s_FramesLeft > 0)
        s_FramesLeft--;
    return s_FramesLeft != 0;
}

void Platform_Vibrate(float strength, int milliseconds)
{
    (void)strength;
    (void)milliseconds;
}

void Platform_SetLight(int color)
{
    (void)color;
}

void Platform_GetPointer(PlatformPointer *pointer)
{
    const char *next = s_Points;
    memset(pointer, 0, sizeof(*pointer));
    while (*next) {
        int frame, isClick = 0;
        float x, y;
        if (sscanf(next, "%d:%f:%f:%d", &frame, &x, &y, &isClick) < 3 || s_Frame < frame)
            return;
        pointer->x = x;
        pointer->y = y;
        pointer->isThere = 1;
        pointer->clicks += isClick;
        pointer->isPressed = isClick && s_Frame < frame + PRESS_LENGTH;
        next += strcspn(next, ",");
        next += *next == ',';
    }
}

int Platform_WantsPause(void)
{
    return 0;
}

static int s_CaptureFrame;

void Platform_StartCapture(PlatformDevice device)
{
    (void)device;
    s_CaptureFrame = s_Frame;
}

int Platform_GetCaptured(void)
{
    return s_Frame > s_CaptureFrame + 60 ? 8 : 0;
}

void Platform_GetInputName(PlatformDevice device, int code, char *name, int size)
{
    snprintf(name, size, "%s %d", device == PLATFORM_DEVICE_KEYBOARD ? "Key" : "Button", code);
}

PlatformDevice Platform_GetButtonLabel(uint32_t button, char *name, int size)
{
    static const uint32_t bits[8] = {BUTTON_CIRCLE, 0x4000, 0x8000, 0x1000, 0x0100, 0x0200, 0x0008, 0x0001};
    static const char *const names[4][8] = {
        {"○", "×", "□", "△", "L1", "R1", "Start", "Back"},
        {"A", "B", "X", "Y", "LB", "RB", "Start", "Back"},
        {"Space", "C", "R", "Tab", "Q", "E", "Return", "M"},
        {"Left Click", "Right Click", "R", "Tab", "Q", "E", "Return", "M"},
    };
    int i;
    for (i = 0; i < 8; i++) {
        if (bits[i] == button)
            snprintf(name, size, "%s", names[s_Labels - 1][i]);
    }
    return s_Labels < SYMBOLS_KEYBOARD ? PLATFORM_DEVICE_GAMEPAD : PLATFORM_DEVICE_KEYBOARD;
}

int Platform_GetLabelChange(void)
{
    return s_Labels;
}

// Made-up machines are as good as any for looking at the menu.
int Platform_GetChoice(int setting, int index, int *value, char *name, int size)
{
    static const int sizes[] = {3840 << 16 | 2160, 2560 << 16 | 1440, 1920 << 16 | 1080, 1280 << 16 | 720};
    if (setting == SETTING_MONITOR && index < 2) {
        *value = index;
        snprintf(name, size, "%d: Test %d", index + 1, index + 1);
        return 1;
    }
    if (setting == SETTING_SIZE && index < 4) {
        *value = sizes[index];
        snprintf(name, size, "%dx%d", sizes[index] >> 16, sizes[index] & 0xFFFF);
        return 1;
    }
    if (setting == SETTING_SOUND_DEVICE && index < 2) {
        *value = index + 1;
        snprintf(name, size, index ? "Test Headphones (High Definition Audio)" : "スピーカー (Test Audio)");
        return 1;
    }
    if (setting == SETTING_RENDERER && index < 2) {
        *value = index ? RENDERER_OPENGL : RENDERER_VULKAN;
        snprintf(name, size, index ? "OpenGL" : "Vulkan");
        return 1;
    }
    return 0;
}

int Platform_WantsFast(void)
{
    return s_Frame >= s_FastFrom && s_Frame < s_FastTo;
}

int Platform_TakeAction(int action)
{
    const char *next = s_Actions;
    while (*next) {
        int frame, wanted;
        if (sscanf(next, "%d:%d", &frame, &wanted) < 2 || s_Frame < frame)
            return 0;
        if (wanted == action && frame > s_LastAction) {
            s_LastAction = frame;
            return 1;
        }
        next += strcspn(next, ",");
        next += *next == ',';
    }
    return 0;
}

void Platform_UpdatePicture(void)
{
}

void Platform_TakePicture(void)
{
    Platform_Log("test: picture taken");
}

uint64_t Platform_GetMicroseconds(void)
{
    return ++s_Time;
}

void Platform_Sleep(uint32_t microseconds)
{
    s_Time += microseconds;
}

void Platform_GetLocalDate(PlatformDate *date)
{
    date->year = 2013;
    date->month = 3;
    date->day = 28;
    date->hour = 12;
    date->minute = 0;
    date->second = (int)(s_Time / 1000000) % 60;
}

void Platform_GetDrawableSize(int *width, int *height)
{
    *width = s_WindowWidth ? s_WindowWidth : 480;
    *height = s_WindowHeight ? s_WindowHeight : 272;
}

void Platform_PeekLook(PlatformLook *look)
{
    memset(look, 0, sizeof(*look));
}

void Platform_ReadLook(PlatformLook *look)
{
    const char *next = s_Looks;
    int from, to, x, y;
    memset(look, 0, sizeof(*look));
    while (sscanf(next, "%d:%d:%d:%d", &from, &to, &x, &y) == 4) {
        if (s_Frame >= from && s_Frame < to) {
            look->stickX = x / 100.0f;
            look->stickY = y / 100.0f;
        }
        next = strchr(next, ',');
        if (!next)
            break;
        next++;
    }
}

// With --skip only the pictures to save are drawn, and a few before them, which some effects build on.
// --draw-from N ends that at frame N.
int Platform_WantsPicture(void)
{
    if (!s_IsSkipping || (s_DrawFrom && s_Frame >= s_DrawFrom))
        return 1;
    return SmallPicture_IsWanted() || (s_PictureStep && (s_PictureCount + DRAWN_BEFORE) % s_PictureStep <= DRAWN_BEFORE);
}

int Platform_IsHandheld(void)
{
    return 0;
}

int Platform_GetMonitorSize(int *width, int *height)
{
    *width = s_MonitorWidth;
    *height = s_MonitorHeight;
    return s_MonitorWidth != 0;
}

int Platform_AskForFile(const char *label, PlatformFileKind kind, char *path, int size)
{
    (void)kind;
    (void)path;
    (void)size;
    Platform_Log(label);
    return 0;
}

int Platform_TakeDropped(char *path, int size)
{
    const char *next = s_Drops;
    while (*next) {
        char *name;
        const int frame = (int)strtol(next, &name, 10);
        const int length = (int)strcspn(name, ",");
        if (*name == ':' && frame == s_Frame) {
            snprintf(path, (size_t)size, "%.*s", length - 1, name + 1);
            return 1;
        }
        next = name + length;
        next += *next == ',';
    }
    return 0;
}

void Platform_SetIcon(const uint32_t *pixels, int size)
{
    (void)pixels;
    (void)size;
}

int Platform_HasShortcuts(void)
{
    return 1;
}

int Platform_MakeShortcut(void)
{
    Platform_Log("test: shortcut made");
    return 1;
}

int Platform_OpenWebPage(const char *address)
{
    Platform_Log(address);
    return 1;
}

int Platform_LoadWebText(const char *address, char *text, int size)
{
    Platform_Log(address);
    return s_Newest ? snprintf(text, (size_t)size, "%s", s_Newest) : 0;
}

#ifndef _WIN32
void Platform_GetSystemName(char *name, int size)
{
    snprintf(name, (size_t)size, "Test");
}
#endif

static void SavePicture(const char *name, const uint32_t *pixels, int width, int height)
{
    FILE *file = fopen(name, "wb");
    int i;
    if (!file)
        return;
    fprintf(file, "P6 %d %d 255\n", width, height);
    for (i = 0; i < width * height; i++) {
        unsigned char rgb[3] = {pixels[i] & 0xFF, pixels[i] >> 8 & 0xFF, pixels[i] >> 16 & 0xFF};
        fwrite(rgb, 1, sizeof(rgb), file);
    }
    fclose(file);
}

// With --window every different picture of the installation is saved as window-NNNNN.ppm, with the number of its frame.
void Platform_ShowWindow(const uint32_t *pixels, int width, int height)
{
    static uint32_t last;
    uint32_t sum = 0;
    char name[32];
    int i;
    for (i = 0; i < width * height; i++)
        sum = sum * 31 + pixels[i];
    if (!s_WindowWidth || sum == last)
        return;
    last = sum;
    snprintf(name, sizeof(name), "window-%05d.ppm", s_Frame);
    SavePicture(name, pixels, width, height);
}

// Saves every so many pictures as picture-NNNNN.ppm in the current folder, with --pictures-from N only from frame N on.
void Platform_Present(const uint32_t *pixels, int width, int height)
{
    char name[32];
    int number = s_PictureCount++;
    if (SmallPicture_IsWanted())
        SmallPicture_Take(pixels, width, height);
    if (!s_PictureStep || number % s_PictureStep || s_Frame < s_PicturesFrom)
        return;
    snprintf(name, sizeof(name), "picture-%05d.ppm", number);
    SavePicture(name, pixels, width, height);
}

// With --story-seed N the repeated presses vary: mostly the button itself, sometimes down for other answers cross to leave,
// and select for a name.
static uint32_t ChooseButton(int turn)
{
    static const uint32_t s_NameButtons[] = {BUTTON_SELECT, BUTTON_UP, BUTTON_CIRCLE, BUTTON_UP, BUTTON_CIRCLE};
    if (Jump_IsNaming())
        return s_NameButtons[turn % 5];
    uint32_t number = ((uint32_t)turn + s_StorySeed * 7919u) * 2654435761u >> 16;
    if (number % 64 == 5)
        return BUTTON_SELECT;
    if (number % 16 == 0)
        return BUTTON_CROSS;
    return number % 16 < 4 ? BUTTON_DOWN : s_RepeatButton;
}

// --repeat 3000:20:2000 presses the button 2000 every 20 frames from frame 3000 on, and with
// another :9000 behind it until frame 9000. In battles the attack, which is on the button up, takes turns with it.
// --press 1500:2000,1600:40 holds the button 2000 (hexadecimal, as in sceCtrlReadBufferPositive) at frame 1500, then 40.
void Platform_ReadPad(PlatformPad *pad)
{
    PlatformPointer pointer;
    const char *at = s_Presses;
    pad->buttons = 0;
    if (s_RepeatStep && !Jump_IsWalking() && s_Frame >= s_RepeatFrom && (!s_RepeatEnd || s_Frame < s_RepeatEnd) &&
        s_Frame % s_RepeatStep < PRESS_LENGTH)
        pad->buttons = Jump_IsFighting() && s_Frame / s_RepeatStep % 2 ? BUTTON_UP
            : s_StorySeed                                              ? ChooseButton(s_Frame / s_RepeatStep)
                                                                       : s_RepeatButton;
    while (*at) {
        char *end;
        int frame = (int)strtol(at, &end, 10);
        uint32_t button = *end == ':' ? (uint32_t)strtoul(end + 1, &end, 16) : 0;
        if (s_Frame >= frame && s_Frame < frame + PRESS_LENGTH)
            pad->buttons |= button;
        at = *end ? end + 1 : end;
    }
    pad->stickX = s_StickFrom && s_Frame >= s_StickFrom ? s_StickX : 128;
    pad->stickY = s_StickFrom && s_Frame >= s_StickFrom ? s_StickY : 128;
    Platform_GetPointer(&pointer);
    if (pointer.isPressed)
        pad->buttons |= BUTTON_CIRCLE;
}

PlatformDevice Platform_GetDevice(void)
{
    return s_TypeFrom ? PLATFORM_DEVICE_KEYBOARD : PLATFORM_DEVICE_GAMEPAD;
}

void Platform_SetTyping(PlatformTyping typing, int x, int y)
{
    (void)x;
    (void)y;
    s_IsTyping = typing != PLATFORM_TYPING_OFF;
}

int Platform_ReadText(char text[PLATFORM_TEXT_SIZE])
{
    int length = 1;
    if (!s_IsTyping || s_Frame < s_TypeFrom || !*s_Type)
        return 0;
    if (s_Type[0] == '\\' && s_Type[1]) {
        text[0] = s_Type[1] == 'b' ? '\b' : '\n';
        text[1] = 0;
        s_Type += 2;
        return 1;
    }
    while ((s_Type[length] & 0xC0) == 0x80 && length < PLATFORM_TEXT_SIZE - 1)
        length++;
    memcpy(text, s_Type, length);
    text[length] = 0;
    s_Type += length;
    return 1;
}

void Platform_WriteAudio(const int16_t *samples, const int16_t *effects, int frames)
{
    int i;
    (void)effects;
    if (!s_Sound)
        return;
    // Low byte first on every machine, so that two recordings can be compared
    for (i = 0; i < frames * 2; i++) {
        putc(samples[i] & 0xFF, s_Sound);
        putc(samples[i] >> 8 & 0xFF, s_Sound);
    }
}
