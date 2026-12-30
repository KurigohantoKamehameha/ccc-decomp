// Semaphores, event flags and mutexes.
#include "kernel.h"

#include <string.h>

#define EVENT_WAIT_ANY 1
#define EVENT_CLEAR_ALL 0x10
#define EVENT_CLEAR_PATTERN 0x20

typedef struct Semaphore {
    KernelObject object;
    int count;
    int maximum;
} Semaphore;

typedef struct EventFlag {
    KernelObject object;
    unsigned int attributes;
    unsigned int initial;
    unsigned int pattern;
} EventFlag;

typedef struct Mutex {
    KernelObject object;
    int owner;
    int count;
} Mutex;

int sceKernelCreateSema(const char *name, int attributes, int initial, int maximum, void *option)
{
    Semaphore *semaphore = Kernel_NewObject(KERNEL_SEMAPHORE, name, sizeof(Semaphore));
    (void)attributes;
    (void)option;
    semaphore->count = initial;
    semaphore->maximum = maximum;
    return semaphore->object.id;
}

int sceKernelDeleteSema(int id)
{
    Semaphore *semaphore = Kernel_FindObject(KERNEL_SEMAPHORE, id);
    if (!semaphore)
        return KERNEL_ERROR_UNKNOWN_SEMAPHORE;
    Kernel_Wake(semaphore);
    Kernel_DeleteObject(semaphore);
    return 0;
}

int sceKernelSignalSema(int id, int count)
{
    Semaphore *semaphore = Kernel_FindObject(KERNEL_SEMAPHORE, id);
    if (!semaphore)
        return KERNEL_ERROR_UNKNOWN_SEMAPHORE;
    semaphore->count += count;
    if (semaphore->count > semaphore->maximum)
        semaphore->count = semaphore->maximum;
    Kernel_Wake(semaphore);
    Kernel_Enter();
    return 0;
}

int sceKernelWaitSema(int id, int count, const unsigned int *timeout)
{
    uint64_t deadline = Kernel_GetDeadline(timeout);
    Kernel_Enter();
    for (;;) {
        Semaphore *semaphore = Kernel_FindObject(KERNEL_SEMAPHORE, id);
        if (!semaphore)
            return KERNEL_ERROR_UNKNOWN_SEMAPHORE;
        if (semaphore->count >= count) {
            semaphore->count -= count;
            return 0;
        }
        if (!Kernel_WaitFor(semaphore, deadline, 0))
            return KERNEL_ERROR_TIMEOUT;
    }
}

int sceKernelCreateEventFlag(const char *name, int attributes, int pattern, void *option)
{
    EventFlag *flag = Kernel_NewObject(KERNEL_EVENT_FLAG, name, sizeof(EventFlag));
    (void)option;
    flag->attributes = attributes;
    flag->initial = pattern;
    flag->pattern = pattern;
    return flag->object.id;
}

int sceKernelDeleteEventFlag(int id)
{
    EventFlag *flag = Kernel_FindObject(KERNEL_EVENT_FLAG, id);
    if (!flag)
        return KERNEL_ERROR_UNKNOWN_EVENT_FLAG;
    Kernel_Wake(flag);
    Kernel_DeleteObject(flag);
    return 0;
}

int sceKernelSetEventFlag(int id, unsigned int bits)
{
    EventFlag *flag = Kernel_FindObject(KERNEL_EVENT_FLAG, id);
    if (!flag)
        return KERNEL_ERROR_UNKNOWN_EVENT_FLAG;
    flag->pattern |= bits;
    Kernel_Wake(flag);
    Kernel_Enter();
    return 0;
}

// Keeps the bits given and clears the others.
int sceKernelClearEventFlag(int id, unsigned int bits)
{
    EventFlag *flag = Kernel_FindObject(KERNEL_EVENT_FLAG, id);
    if (!flag)
        return KERNEL_ERROR_UNKNOWN_EVENT_FLAG;
    flag->pattern &= bits;
    return 0;
}

static int WaitEventFlag(int id, unsigned int bits, unsigned int mode, unsigned int *result, const unsigned int *timeout, int runCallbacks)
{
    uint64_t deadline = Kernel_GetDeadline(timeout);
    Kernel_Enter();
    for (;;) {
        EventFlag *flag = Kernel_FindObject(KERNEL_EVENT_FLAG, id);
        unsigned int found;
        if (!flag)
            return KERNEL_ERROR_UNKNOWN_EVENT_FLAG;
        found = flag->pattern & bits;
        if ((mode & EVENT_WAIT_ANY) ? found != 0 : found == bits) {
            if (result)
                *result = flag->pattern;
            if (mode & EVENT_CLEAR_ALL)
                flag->pattern = 0;
            if (mode & EVENT_CLEAR_PATTERN)
                flag->pattern &= ~bits;
            return 0;
        }
        if (!Kernel_WaitFor(flag, deadline, runCallbacks)) {
            flag = Kernel_FindObject(KERNEL_EVENT_FLAG, id);
            if (result && flag)
                *result = flag->pattern;
            return KERNEL_ERROR_TIMEOUT;
        }
    }
}

int sceKernelWaitEventFlag(int id, unsigned int bits, unsigned int mode, unsigned int *result, const unsigned int *timeout)
{
    return WaitEventFlag(id, bits, mode, result, timeout, 0);
}

int sceKernelWaitEventFlagCB(int id, unsigned int bits, unsigned int mode, unsigned int *result, const unsigned int *timeout)
{
    return WaitEventFlag(id, bits, mode, result, timeout, 1);
}

typedef struct EventFlagInfo {
    int size;
    char name[32];
    unsigned int attributes;
    unsigned int initial;
    unsigned int pattern;
    int waitingThreads;
} EventFlagInfo;

int sceKernelReferEventFlagStatus(int id, EventFlagInfo *info)
{
    EventFlag *flag = Kernel_FindObject(KERNEL_EVENT_FLAG, id);
    if (!flag)
        return KERNEL_ERROR_UNKNOWN_EVENT_FLAG;
    memcpy(info->name, flag->object.name, sizeof(info->name));
    info->attributes = flag->attributes;
    info->initial = flag->initial;
    info->pattern = flag->pattern;
    info->waitingThreads = 0;
    return 0;
}

static int LockMutex(int id, int count, const unsigned int *timeout, int runCallbacks)
{
    uint64_t deadline = Kernel_GetDeadline(timeout);
    Kernel_Enter();
    for (;;) {
        Mutex *mutex = Kernel_FindObject(KERNEL_MUTEX, id);
        if (!mutex)
            return KERNEL_ERROR_UNKNOWN_MUTEX;
        if (!mutex->count || mutex->owner == Kernel_GetThreadId()) {
            mutex->owner = Kernel_GetThreadId();
            mutex->count += count;
            return 0;
        }
        if (!Kernel_WaitFor(mutex, deadline, runCallbacks))
            return KERNEL_ERROR_TIMEOUT;
    }
}

int sceKernelCreateMutex(const char *name, int attributes, int count, void *option)
{
    Mutex *mutex = Kernel_NewObject(KERNEL_MUTEX, name, sizeof(Mutex));
    (void)attributes;
    (void)option;
    mutex->count = count;
    mutex->owner = count ? Kernel_GetThreadId() : 0;
    return mutex->object.id;
}

int sceKernelDeleteMutex(int id)
{
    Mutex *mutex = Kernel_FindObject(KERNEL_MUTEX, id);
    if (!mutex)
        return KERNEL_ERROR_UNKNOWN_MUTEX;
    Kernel_Wake(mutex);
    Kernel_DeleteObject(mutex);
    return 0;
}

int sceKernelLockMutex(int id, int count, const unsigned int *timeout)
{
    return LockMutex(id, count, timeout, 0);
}

int sceKernelUnlockMutex(int id, int count)
{
    Mutex *mutex = Kernel_FindObject(KERNEL_MUTEX, id);
    if (!mutex)
        return KERNEL_ERROR_UNKNOWN_MUTEX;
    if (mutex->count < count)
        return KERNEL_ERROR_MUTEX_NOT_LOCKED;
    mutex->count -= count;
    if (!mutex->count) {
        mutex->owner = 0;
        Kernel_Wake(mutex);
        Kernel_Enter();
    }
    return 0;
}

// A light mutex lives in 32 bytes of the game's memory. The first word holds the number of the real one.
int sceKernelCreateLwMutex(int *work, const char *name, int attributes, int count, void *option)
{
    work[0] = sceKernelCreateMutex(name, attributes, count, option);
    return 0;
}

int sceKernelDeleteLwMutex(int *work)
{
    int result = sceKernelDeleteMutex(work[0]);
    work[0] = 0;
    return result;
}

int sceKernelLockLwMutex(int *work, int count, const unsigned int *timeout)
{
    return LockMutex(work[0], count, timeout, 0);
}

int sceKernelLockLwMutexCB(int *work, int count, const unsigned int *timeout)
{
    return LockMutex(work[0], count, timeout, 1);
}

int sceKernelUnlockLwMutex(int *work, int count)
{
    return sceKernelUnlockMutex(work[0], count);
}
