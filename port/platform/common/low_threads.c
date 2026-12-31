// Threads of 64-bit programs on systems with POSIX calls.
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

// The game keeps addresses of variables on the stack in 4 bytes, so its stacks have to lie in low memory.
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
#endif
