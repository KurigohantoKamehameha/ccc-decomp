// What the files of port/psp share. The game itself only sees the PSP's own names.
#ifndef PORT_KERNEL_H
#define PORT_KERNEL_H

#include "address.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define KERNEL_ERROR_NO_MEMORY ((int)0x80020190)
#define KERNEL_ERROR_UNKNOWN_THREAD ((int)0x80020198)
#define KERNEL_ERROR_UNKNOWN_SEMAPHORE ((int)0x80020199)
#define KERNEL_ERROR_UNKNOWN_EVENT_FLAG ((int)0x8002019A)
#define KERNEL_ERROR_UNKNOWN_CALLBACK ((int)0x800201A1)
#define KERNEL_ERROR_NOT_DORMANT ((int)0x800201A4)
#define KERNEL_ERROR_TIMEOUT ((int)0x800201A8)
#define KERNEL_ERROR_UNKNOWN_MUTEX ((int)0x800201C3)
#define KERNEL_ERROR_MUTEX_NOT_LOCKED ((int)0x800201C7)
#define KERNEL_ERROR_UNKNOWN_BLOCK ((int)0x800200CB)

#define KERNEL_NO_DEADLINE UINT64_MAX
#define VBLANK_MICROSECONDS 16683

typedef enum KernelKind {
    KERNEL_THREAD,
    KERNEL_CALLBACK,
    KERNEL_SEMAPHORE,
    KERNEL_EVENT_FLAG,
    KERNEL_MUTEX,
    KERNEL_BLOCK
} KernelKind;

// Every kernel object starts with this.
typedef struct KernelObject {
    struct KernelObject *next;
    int id;
    KernelKind kind;
    char name[32];
} KernelObject;

void *Kernel_NewObject(KernelKind kind, const char *name, int size);
void *Kernel_FindObject(KernelKind kind, int id);
void Kernel_DeleteObject(void *object);

// Runs the game: starts its first thread and returns when the game ends.
void Kernel_Run(int (*entry)(int, void *), int priority, int stackSize);
void Kernel_Exit(void) __attribute__((noreturn));
void Kernel_LogThreads(void);
// How often the screen is drawn; the PSP's 60 vertical blanks per second stay.
void Kernel_SetPictureRate(int rate);

// Every system call that may switch threads begins with this. It lets time pass and interrupts happen.
void Kernel_Enter(void);
uint64_t Kernel_GetTime(void);
// When the last vertical blank was, and when the picture is due that is being shown. Both are steadier than the clock.
uint64_t Kernel_GetVblankTime(void);
uint64_t Kernel_GetPictureTime(void);
// How many times faster than usual the game runs.
int Kernel_GetSpeed(void);
int Kernel_GetThreadId(void);
// Waits until something wakes the object or the time is over. Can wake for nothing, so callers test their condition in a loop.
// Returns 0 once the deadline has passed.
int Kernel_WaitFor(const void *object, uint64_t deadline, int runCallbacks);
void Kernel_Wake(const void *object);
uint64_t Kernel_GetDeadline(const unsigned int *timeout);
void Kernel_Notify(int callback, int argument);
typedef void (*InterruptHandler)(int, void *, void *);
void Kernel_RunInterrupt(InterruptHandler handler, int id, void *argument, void *extra);

int Kernel_GetVblankCount(void);
// Renderers count each new picture; the other one gives those of the last second.
void Kernel_CountPicture(void);
int Kernel_GetPictureRate(void);
void Kernel_WaitVblank(int runCallbacks);

void Kernel_InitMemory(void);
uint32_t Kernel_GetVideoMemory(void);
int Kernel_IsGameAddress(uint32_t address);

// Sends the sound that is due to the platform. Runs once per vblank.
void Audio_Play(void);
void Ge_LogTotals(void);


void Kernel_Log(const char *format, ...) __attribute__((format(printf, 1, 2)));

#ifdef __cplusplus
}
#endif

#endif
