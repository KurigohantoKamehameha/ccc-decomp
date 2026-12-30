// Everything the port asks of the machine it runs on. A new platform is a folder next to this file that implements it;
// nothing outside port/platform/ may include a system or library header of one platform.
#ifndef PORT_PLATFORM_H
#define PORT_PLATFORM_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Start and end. Platform_Init returns 0 when the game cannot run here.
int Platform_Init(int argc, char **argv);
void Platform_Shutdown(void);
void Platform_Log(const char *text);
void Platform_Fatal(const char *text);

// Window and frames. PumpEvents returns 0 once the player closes the game.
int Platform_PumpEvents(void);
void Platform_GetDrawableSize(int *width, int *height);
void Platform_Present(void);

// Input, already mapped to PSP buttons (the bits of sceCtrlReadBufferPositive). The stick runs from 0 to 255, centre 128.
typedef struct PlatformPad {
    uint32_t buttons;
    uint8_t stickX;
    uint8_t stickY;
} PlatformPad;
void Platform_ReadPad(PlatformPad *pad);

// Sound: signed 16-bit stereo at 44100 Hz. Blocks until the samples are queued.
int Platform_OpenAudio(void);
void Platform_WriteAudio(const int16_t *samples, int frames);

// Files. Paths use '/' and are relative to the player's game data or save folder.
typedef enum PlatformFolder {
    PLATFORM_FOLDER_DATA,
    PLATFORM_FOLDER_SAVE
} PlatformFolder;
typedef struct PlatformFile PlatformFile;
PlatformFile *Platform_Open(PlatformFolder folder, const char *path, int forWriting);
int64_t Platform_GetSize(PlatformFile *file);
int Platform_ReadAt(PlatformFile *file, int64_t offset, void *to, int size);
int Platform_Write(PlatformFile *file, const void *from, int size);
void Platform_Close(PlatformFile *file);

// Time and threads.
uint64_t Platform_GetMicroseconds(void);
void Platform_Sleep(uint32_t microseconds);
typedef struct PlatformThread PlatformThread;
typedef struct PlatformMutex PlatformMutex;
typedef struct PlatformCondition PlatformCondition;
PlatformThread *Platform_StartThread(void (*entry)(void *), void *argument, int stackSize);
void Platform_JoinThread(PlatformThread *thread);
PlatformMutex *Platform_NewMutex(void);
void Platform_Lock(PlatformMutex *mutex);
void Platform_Unlock(PlatformMutex *mutex);
PlatformCondition *Platform_NewCondition(void);
// Returns 0 when the time ran out. A negative time waits forever.
int Platform_Wait(PlatformCondition *condition, PlatformMutex *mutex, int64_t microseconds);
void Platform_WakeAll(PlatformCondition *condition);

#ifdef __cplusplus
}
#endif

#endif
