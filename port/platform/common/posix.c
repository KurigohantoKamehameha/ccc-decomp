// Files and threads for every platform with POSIX calls.
#define _GNU_SOURCE
#define _FILE_OFFSET_BITS 64
#include "../platform.h"

#include <dirent.h>
#include <pthread.h>
#include <sys/mman.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

struct PlatformFile {
    FILE *handle;
};

static void GetPath(char *out, size_t size, PlatformFolder folder, const char *path)
{
    static const char *const names[] = {"data", "save", "mods", "pictures", "modding"};
    static const char *const variables[] = {"CCC_DATA_FOLDER", "CCC_SAVE_FOLDER", "CCC_MODS_FOLDER", "CCC_PICTURES_FOLDER",
        "CCC_MODDING_FOLDER"};
    const char *root = folder == PLATFORM_FOLDER_NONE ? 0 : getenv(variables[folder]);
    if (folder == PLATFORM_FOLDER_NONE)
        snprintf(out, size, "%s", path);
    else
        snprintf(out, size, "%s/%s", root ? root : names[folder], path);
}

static void MakeFolders(char *path)
{
    char *slash;
    for (slash = strchr(path + 1, '/'); slash; slash = strchr(slash + 1, '/')) {
        *slash = 0;
        mkdir(path, 0755);
        *slash = '/';
    }
}

PlatformFile *Platform_Open(PlatformFolder folder, const char *path, int forWriting)
{
    char full[1024];
    struct stat status;
    PlatformFile *file;
    FILE *handle;
    GetPath(full, sizeof(full), folder, path);
    if (forWriting)
        MakeFolders(full);
    else if (stat(full, &status) || !S_ISREG(status.st_mode))
        return 0;
    handle = fopen(full, forWriting ? "wb" : "rb");
    if (!handle)
        return 0;
    file = malloc(sizeof(*file));
    file->handle = handle;
    return file;
}

int64_t Platform_GetSize(PlatformFile *file)
{
    fseeko(file->handle, 0, SEEK_END);
    return ftello(file->handle);
}

int Platform_ReadAt(PlatformFile *file, int64_t offset, void *to, int size)
{
    if (fseeko(file->handle, offset, SEEK_SET))
        return -1;
    return (int)fread(to, 1, size, file->handle);
}

int Platform_Write(PlatformFile *file, const void *from, int size)
{
    return (int)fwrite(from, 1, size, file->handle);
}

int Platform_Close(PlatformFile *file)
{
    int isWritten = !fclose(file->handle);
    free(file);
    return isWritten;
}

int Platform_Rename(PlatformFolder folder, const char *from, const char *to)
{
    char fullFrom[1024];
    char fullTo[1024];
    GetPath(fullFrom, sizeof(fullFrom), folder, from);
    GetPath(fullTo, sizeof(fullTo), folder, to);
    MakeFolders(fullTo);
    return !rename(fullFrom, fullTo);
}

void Platform_ShowFolder(PlatformFolder folder)
{
    char full[1024];
    GetPath(full, sizeof(full), folder, "");
    Platform_Log(full);
}

void Platform_ListFolder(
    PlatformFolder folder, const char *path, void (*take)(void *argument, const char *name, int isFolder), void *argument)
{
    char full[1024];
    struct dirent *entry;
    struct stat status;
    DIR *opened;
    GetPath(full, sizeof(full), folder, path);
    opened = opendir(full);
    while (opened && (entry = readdir(opened)) != 0) {
        char inside[2048];
        snprintf(inside, sizeof(inside), "%s/%s", full, entry->d_name);
        if (!stat(inside, &status))
            take(argument, entry->d_name, S_ISDIR(status.st_mode));
    }
    if (opened)
        closedir(opened);
}

int Platform_Remove(PlatformFolder folder, const char *path)
{
    char full[1024];
    GetPath(full, sizeof(full), folder, path);
    return !unlink(full);
}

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
    if (start.isDone)
        __atomic_store_n(start.isDone, 1, __ATOMIC_RELEASE);
    return 0;
}

#if __SIZEOF_POINTER__ > 4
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
#else
int Platform_StartThread(void (*entry)(void *), void *argument, int stackSize)
{
    pthread_t thread;
    pthread_attr_t attributes;
    ThreadStart *start = malloc(sizeof(*start));
    int failed;
    start->entry = entry;
    start->argument = argument;
    start->isDone = 0;
    pthread_attr_init(&attributes);
    pthread_attr_setstacksize(&attributes, stackSize);
    pthread_attr_setdetachstate(&attributes, PTHREAD_CREATE_DETACHED);
    failed = pthread_create(&thread, &attributes, RunThread, start);
    pthread_attr_destroy(&attributes);
    return !failed;
}
#endif

int Platform_GetCoreCount(void)
{
    return (int)sysconf(_SC_NPROCESSORS_ONLN);
}

struct PlatformSignal {
    sem_t semaphore;
};

PlatformSignal *Platform_NewSignal(void)
{
    PlatformSignal *signal = malloc(sizeof(*signal));
    sem_init(&signal->semaphore, 0, 0);
    return signal;
}

void Platform_RaiseSignal(PlatformSignal *signal)
{
    sem_post(&signal->semaphore);
}

void Platform_WaitSignal(PlatformSignal *signal)
{
    while (sem_wait(&signal->semaphore)) {
    }
}

void Platform_DeleteSignal(PlatformSignal *signal)
{
    sem_destroy(&signal->semaphore);
    free(signal);
}
