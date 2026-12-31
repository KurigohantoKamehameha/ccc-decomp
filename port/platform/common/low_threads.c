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

// A thread that is done waits for the next one to start: its place would soon belong to something else.
typedef struct Worker {
    void (*entry)(void *);
    void *argument;
    HANDLE wake;
    int isIdle;
} Worker;

typedef struct ThreadStart {
    Worker *worker;
    HANDLE hasBegun;
    int isLow;
} ThreadStart;

static Worker s_Workers[ROOM_COUNT];
static int s_WorkerCount;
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
    Worker *worker = start->worker;
    const int isLow = (uintptr_t)&start < LOW_END;
    start->isLow = isLow;
    SetEvent(start->hasBegun);
    while (isLow) {
        WaitForSingleObject(worker->wake, INFINITE);
        worker->entry(worker->argument);
        __atomic_store_n(&worker->isIdle, 1, __ATOMIC_RELEASE);
    }
    return 0;
}

static Worker *FindIdleWorker(void)
{
    int i;
    for (i = 0; i < s_WorkerCount; i++) {
        if (__atomic_load_n(&s_Workers[i].isIdle, __ATOMIC_ACQUIRE))
            return &s_Workers[i];
    }
    return 0;
}

static Worker *NewWorker(void)
{
    ThreadStart start = {&s_Workers[s_WorkerCount], 0, 0};
    int i;
    if (s_WorkerCount == ROOM_COUNT)
        return 0;
    start.hasBegun = CreateEvent(0, FALSE, FALSE, 0);
    start.worker->wake = CreateEvent(0, FALSE, FALSE, 0);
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
    CloseHandle(start.hasBegun);
    if (!start.isLow) {
        CloseHandle(start.worker->wake);
        return 0;
    }
    s_WorkerCount++;
    return start.worker;
}

int Platform_StartThread(void (*entry)(void *), void *argument, int stackSize)
{
    Worker *worker;
    if (stackSize > ROOM_SIZE)
        return 0;
    AcquireSRWLockExclusive(&s_RoomLock);
    worker = FindIdleWorker();
    if (!worker)
        worker = NewWorker();
    if (worker) {
        worker->entry = entry;
        worker->argument = argument;
        worker->isIdle = 0;
        SetEvent(worker->wake);
    }
    ReleaseSRWLockExclusive(&s_RoomLock);
    return worker != 0;
}
#endif
