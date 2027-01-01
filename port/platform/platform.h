// Everything the port asks of the machine it runs on. A new platform is a folder next to this file that implements it;
// nothing outside port/platform/ may include a system or library header of one platform.
#ifndef PORT_PLATFORM_H
#define PORT_PLATFORM_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// The program itself. The platform calls it from its own main, because some systems start programs in another way.
int Port_Main(int argc, char **argv);

// Files. Paths use '/' and are relative to the installed game data or the save folder. NONE is for paths the player gives.
typedef enum PlatformFolder {
    PLATFORM_FOLDER_DATA,
    PLATFORM_FOLDER_SAVE,
    PLATFORM_FOLDER_MODS,
    PLATFORM_FOLDER_PICTURES,
    // Files of the game in common formats, for making mods
    PLATFORM_FOLDER_MODDING,
    PLATFORM_FOLDER_NONE
} PlatformFolder;

// Start and end. Platform_Init returns 0 when the game cannot run here.
int Platform_Init(int argc, char **argv);
void Platform_Shutdown(void);
void Platform_Log(const char *text);
void Platform_Fatal(const char *text) __attribute__((noreturn));

// Window and frames. PumpEvents returns 0 once the player closes the game.
int Platform_PumpEvents(void);
// Puts the newest picture into the window. Called for every picture of the screen.
void Platform_UpdatePicture(void);
void Platform_GetDrawableSize(int *width, int *height);
// Shows a finished picture: rows from the top, red in the lowest byte of a pixel, the highest byte means nothing.
// Returns 0 when nobody will see the picture being drawn, so that it can be skipped.
int Platform_WantsPicture(void);
void Platform_Present(const uint32_t *pixels, int width, int height);

// Ends the program soon, as when its window is closed, and starts it again with the same options, except those that only choose a
// language or install something. Returns 0 when that does not work.
int Platform_Restart(void);

// What the player can choose in the PC Settings on this machine, such as its monitors. The setting is a SettingId of settings.h.
// Returns 0 when there is no choice with this number.
int Platform_GetChoice(int setting, int index, int *value, char *name, int size);
// Shows the player's own files of a folder in the file manager.
void Platform_ShowFolder(PlatformFolder folder);
// Whether this is a machine to hold, with a small screen, buttons and no mouse to answer a window with.
int Platform_IsHandheld(void);
// The size of the monitor the game is on, or 0 when it is not known
int Platform_GetMonitorSize(int *width, int *height);
// Before the game runs, for the window of the installation. It is drawn like any picture, but as large as Platform_GetDrawableSize says.
void Platform_ShowWindow(const uint32_t *pixels, int width, int height);
// Lets the player choose a file in the window the system has for that. The label says what the files are. Returns 0 when they do not want to.
typedef enum PlatformFileKind { PLATFORM_FILE_IMAGE, PLATFORM_FILE_EXECUTABLE, PLATFORM_FILE_PACK, PLATFORM_FILE_PATCH } PlatformFileKind;
int Platform_AskForFile(const char *label, PlatformFileKind kind, char *path, int size);
// Gets a file that was dropped on the window since the last call. Returns 0 when there is none.
int Platform_TakeDropped(char *path, int size);
// A shortcut to the program on the desktop, on systems that have one. Make returns 0 when it did not work.
int Platform_HasShortcuts(void);
int Platform_MakeShortcut(void);
// Shows a web page in the browser of the system. Returns 0 when it did not work.
int Platform_OpenWebPage(const char *address);
// Loads a short text from the web, which may take many seconds. Returns its length, or 0 when there is none, as without a connection.
int Platform_LoadWebText(const char *address, char *text, int size);
// The name and version of the system, without anything that belongs to the player
void Platform_GetSystemName(char *name, int size);

// Input, already mapped to PSP buttons (the bits of sceCtrlReadBufferPositive). The stick runs from 0 to 255, centre 128.
typedef struct PlatformPad {
    uint32_t buttons;
    uint8_t stickX;
    uint8_t stickY;
} PlatformPad;
void Platform_ReadPad(PlatformPad *pad);
// The right stick from -1 to 1, and the way of the mouse since the last call. Down and right are positive. The mouse only
// counts while the game keeps asking, because the platform then hides its pointer.
typedef struct PlatformLook {
    float stickX, stickY;
    float mouseX, mouseY;
} PlatformLook;
void Platform_ReadLook(PlatformLook *look);
// The way of the mouse alone, which the next call of Platform_ReadLook still gets
void Platform_PeekLook(PlatformLook *look);
// Shakes the gamepad, if that is what the player uses. The strength goes from 0 to 1; a new call replaces the one before.
void Platform_Vibrate(float strength, int milliseconds);
// The icon of the window: a square with rows from the top, red in the lowest byte. Before that it has the program's own.
void Platform_SetIcon(const uint32_t *pixels, int size);
// The colour of the light some gamepads have, as 0xRRGGBB.
void Platform_SetLight(int color);
// The mouse, in points of the PSP's screen. Its left button is a button of the pad as well.
typedef struct PlatformPointer {
    float x, y;
    int isThere;
    int isPressed;
    // How often it was pressed so far, as two quick clicks can look like one long one
    int clicks;
} PlatformPointer;
void Platform_GetPointer(PlatformPointer *pointer);
// Whether the player holds the button for fast-forward.
int Platform_WantsFast(void);
// Whether the player pressed the key or button of an InputAction since this was asked last. For those the PSP did not have.
int Platform_TakeAction(int action);
// Whether the game should stand still, because the player is busy with another window.
int Platform_WantsPause(void);

// The codes of the two triggers of a gamepad in SETTING_BUTTONS, left and right. They stand behind all of its buttons.
#define PLATFORM_FIRST_TRIGGER 101

// What the player used last.
typedef enum PlatformDevice {
    PLATFORM_DEVICE_KEYBOARD,
    PLATFORM_DEVICE_GAMEPAD
} PlatformDevice;
PlatformDevice Platform_GetDevice(void);

// Waits for the next key or button instead of giving it to the game, so that the player can choose a new one. The answer is
// 0 while nothing was pressed, and -1 when the player does not want to. Codes are those of SETTING_KEYS and SETTING_BUTTONS.
void Platform_StartCapture(PlatformDevice device);
int Platform_GetCaptured(void);
void Platform_GetInputName(PlatformDevice device, int code, char *name, int size);
// What the player presses for a button of the PSP: the name of a key, "Left Click", or what stands on the button of the gamepad.
// Returns the device it belongs to.
PlatformDevice Platform_GetButtonLabel(uint32_t button, char *name, int size);
// Another number when those names may have changed. Asking for it costs nothing.
int Platform_GetLabelChange(void);

// Typing with the input methods of the system. While it is on, keys that write something are not buttons of the game.
// For Japanese and Chinese it starts with an input method of that language if the system has one. What that shows appears at the given place,
// in points of the PSP's screen.
typedef enum PlatformTyping {
    PLATFORM_TYPING_OFF,
    PLATFORM_TYPING_LATIN,
    PLATFORM_TYPING_JAPANESE,
    PLATFORM_TYPING_CHINESE
} PlatformTyping;
void Platform_SetTyping(PlatformTyping typing, int x, int y);
// Gets the next character in UTF-8, "\b" to erase one and "\n" for the Enter key. Returns 0 when there is none.
#define PLATFORM_TEXT_SIZE 5
int Platform_ReadText(char text[PLATFORM_TEXT_SIZE]);

// Sound: signed 16-bit stereo at 44100 Hz. Must not wait; it is called with what the last frame needs.
// The effects are the part of it that a gamepad may let the hands feel.
void Platform_WriteAudio(const int16_t *samples, const int16_t *effects, int frames);

typedef struct PlatformFile PlatformFile;
PlatformFile *Platform_Open(PlatformFolder folder, const char *path, int forWriting);
int64_t Platform_GetSize(PlatformFile *file);
int Platform_ReadAt(PlatformFile *file, int64_t offset, void *to, int size);
int Platform_Write(PlatformFile *file, const void *from, int size);
// Returns 0 when something written before did not reach the disk.
int Platform_Close(PlatformFile *file);
// Replaces a file that already has the new name, and makes the folders for it. Like Remove, only for single files.
int Platform_Rename(PlatformFolder folder, const char *from, const char *to);
int Platform_Remove(PlatformFolder folder, const char *path);
// Calls the function for everything in a folder, in no order. Nothing happens when there is no such folder.
void Platform_ListFolder(
    PlatformFolder folder, const char *path, void (*take)(void *argument, const char *name, int isFolder), void *argument);

// Time. Sleep may return early.
// Puts the picture that is shown into the folder of the player's pictures.
void Platform_TakePicture(void);

uint64_t Platform_GetMicroseconds(void);
void Platform_Sleep(uint32_t microseconds);
typedef struct PlatformDate {
    int year, month, day, hour, minute, second;
} PlatformDate;
void Platform_GetLocalDate(PlatformDate *date);

// Threads. The PSP layer lets only one of them run at a time, except for its own helpers. Signals are
// counted: each time one is raised lets one wait end.
typedef struct PlatformSignal PlatformSignal;
int Platform_StartThread(void (*entry)(void *), void *argument, int stackSize);
int Platform_GetCoreCount(void);
PlatformSignal *Platform_NewSignal(void);
void Platform_RaiseSignal(PlatformSignal *signal);
void Platform_WaitSignal(PlatformSignal *signal);
void Platform_DeleteSignal(PlatformSignal *signal);

// Memory at a fixed address, filled with zeros. Graphics commands hold 28-bit addresses. Returns 0 when the place is taken.
void *Platform_ReserveMemory(uint32_t address, uint32_t size);
// Memory whose address the game can keep in 4 bytes, also on 64-bit systems. Starts empty.
void *Platform_NewLowMemory(size_t size);
void Platform_DeleteLowMemory(void *memory, size_t size);

#ifdef __cplusplus
}
#endif

#endif
