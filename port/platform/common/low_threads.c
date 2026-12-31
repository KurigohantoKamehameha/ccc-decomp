// Threads of 64-bit programs. The game keeps addresses of variables on the stack in 4 bytes, so its stacks have to lie in low memory.
#define _GNU_SOURCE
#include "../platform.h"

#if !defined(_WIN32) && __SIZEOF_POINTER__ > 4
#include <pthread.h>
#include <stdlib.h>
#include <sys/mman.h>

typedef struct ThreadStart {
    void (*entry)(void *);
    void *argument;
    int *isDone;
} ThreadStart;

static void *RunThread(void *argument)
{
    ThreadStart start = *(ThreadStart *)argument;
    free(argument);
    start.entry(start.argument);
    __atomic_store_n(start.isDone, 1, __ATOMIC_RELEASE);
    return 0;
}

#define MAX_STACKS 64

static struct {
    void *memory;
    size_t size;
    pthread_t thread;
    int isUsed, isDone;
} s_Stacks[MAX_STACKS];
static pthread_mutex_t s_StackMutex = PTHREAD_MUTEX_INITIALIZER;

int Platform_StartThread(void (*entry)(void *), void *argument, int stackSize)
{
    const size_t size = ((size_t)stackSize + 0x1FFFF) & ~(size_t)0xFFFF;
    pthread_attr_t attributes;
    ThreadStart *start;
    int i, isStarted = 0;
    pthread_mutex_lock(&s_StackMutex);
    for (i = 0; i < MAX_STACKS; i++) {
        if (s_Stacks[i].isUsed && __atomic_load_n(&s_Stacks[i].isDone, __ATOMIC_ACQUIRE)) {
            pthread_join(s_Stacks[i].thread, 0);
            s_Stacks[i].isUsed = 0;
        }
    }
    for (i = 0; i < MAX_STACKS; i++) {
        if (!s_Stacks[i].isUsed && (!s_Stacks[i].memory || s_Stacks[i].size == size))
            break;
    }
    if (i < MAX_STACKS && !s_Stacks[i].memory) {
        s_Stacks[i].memory = Platform_NewLowMemory(size);
        s_Stacks[i].size = size;
        // The lowest page stops a stack that grows too far.
        if (s_Stacks[i].memory)
            mprotect(s_Stacks[i].memory, 4096, PROT_NONE);
    }
    if (i < MAX_STACKS && s_Stacks[i].memory) {
        start = malloc(sizeof(*start));
        start->entry = entry;
        start->argument = argument;
        start->isDone = &s_Stacks[i].isDone;
        s_Stacks[i].isDone = 0;
        pthread_attr_init(&attributes);
        pthread_attr_setstack(&attributes, s_Stacks[i].memory, size);
        isStarted = !pthread_create(&s_Stacks[i].thread, &attributes, RunThread, start);
        s_Stacks[i].isUsed = isStarted;
        pthread_attr_destroy(&attributes);
    }
    pthread_mutex_unlock(&s_StackMutex);
    return isStarted;
}
#elif defined(_WIN64)
#include <process.h>
#include <stdint.h>
#include <windows.h>

// Windows does not let a program say where a stack goes, but takes the lowest place that is free. So rooms are held there from the
// start, and one is given up right before a thread needs it.
#define ROOM_SIZE 0x100000
#define ROOM_COUNT 64
#define ROOMS_START 0x20000000u
#define LOW_END 0x80000000u

typedef struct ThreadStart {
    void (*entry)(void *);
    void *argument;
    HANDLE hasBegun;
    int isLow;
} ThreadStart;

static void *s_Rooms[ROOM_COUNT];
static SRWLOCK s_RoomLock = SRWLOCK_INIT;

static void HoldRooms(void)
{
    int i;
    for (i = 0; i < ROOM_COUNT; i++) {
        if (!s_Rooms[i])
            s_Rooms[i] = VirtualAlloc((void *)(uintptr_t)(ROOMS_START + i * ROOM_SIZE), ROOM_SIZE, MEM_RESERVE, PAGE_NOACCESS);
    }
}

__attribute__((constructor)) static void HoldFirstRooms(void)
{
    HoldRooms();
}

static void GiveRoom(void)
{
    int i;
    for (i = 0; i < ROOM_COUNT; i++) {
        if (s_Rooms[i]) {
            VirtualFree(s_Rooms[i], 0, MEM_RELEASE);
            s_Rooms[i] = 0;
            return;
        }
    }
}

static unsigned __stdcall RunThread(void *argument)
{
    ThreadStart *start = argument;
    const ThreadStart copy = *start;
    const int isLow = (uintptr_t)&copy < LOW_END;
    start->isLow = isLow;
    SetEvent(copy.hasBegun);
    if (isLow)
        copy.entry(copy.argument);
    return 0;
}

int Platform_StartThread(void (*entry)(void *), void *argument, int stackSize)
{
    ThreadStart start = {entry, argument, CreateEvent(0, FALSE, FALSE, 0), 0};
    int i;
    if (stackSize > ROOM_SIZE)
        return 0;
    AcquireSRWLockExclusive(&s_RoomLock);
    // Something else may take the place first, but not every time.
    for (i = 0; i < ROOM_COUNT && !start.isLow; i++) {
        HANDLE thread;
        HoldRooms();
        GiveRoom();
        thread = (HANDLE)_beginthreadex(0, ROOM_SIZE, RunThread, &start, STACK_SIZE_PARAM_IS_A_RESERVATION, 0);
        if (!thread)
            break;
        WaitForSingleObject(start.hasBegun, INFINITE);
        CloseHandle(thread);
    }
    ReleaseSRWLockExclusive(&s_RoomLock);
    CloseHandle(start.hasBegun);
    return start.isLow;
}
#endif
