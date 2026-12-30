// Files, threads and memory for every platform with POSIX calls.
#define _GNU_SOURCE
#define _FILE_OFFSET_BITS 64
#include "../platform.h"

#include <execinfo.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <ucontext.h>
#include <unistd.h>

struct PlatformFile {
    FILE *handle;
};

static void GetPath(char *out, size_t size, PlatformFolder folder, const char *path)
{
    const char *root = getenv(folder == PLATFORM_FOLDER_SAVE ? "CCC_SAVE_FOLDER" : "CCC_DATA_FOLDER");
    if (path[0] == '/')
        snprintf(out, size, "%s", path);
    else
        snprintf(out, size, "%s/%s", root ? root : folder == PLATFORM_FOLDER_SAVE ? "save" : ".", path);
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

void Platform_Close(PlatformFile *file)
{
    fclose(file->handle);
    free(file);
}

typedef struct ThreadStart {
    void (*entry)(void *);
    void *argument;
} ThreadStart;

static void *RunThread(void *argument)
{
    ThreadStart start = *(ThreadStart *)argument;
    free(argument);
    start.entry(start.argument);
    return 0;
}

int Platform_StartThread(void (*entry)(void *), void *argument, int stackSize)
{
    pthread_t thread;
    pthread_attr_t attributes;
    ThreadStart *start = malloc(sizeof(*start));
    int failed;
    start->entry = entry;
    start->argument = argument;
    pthread_attr_init(&attributes);
    pthread_attr_setstacksize(&attributes, stackSize);
    pthread_attr_setdetachstate(&attributes, PTHREAD_CREATE_DETACHED);
    failed = pthread_create(&thread, &attributes, RunThread, start);
    pthread_attr_destroy(&attributes);
    return !failed;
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

void *Platform_ReserveMemory(uint32_t address, uint32_t size)
{
    void *wanted = (void *)(uintptr_t)address;
    void *got = mmap(wanted, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    return got == wanted ? got : 0;
}

// Prints where the program was, for `addr2line -fipe ccc`, and lets the crash happen.
static void LogCrash(int number, siginfo_t *info, void *context)
{
    static const char text[] = "crash, called from:\n";
    void *calls[32];
    signal(number, SIG_DFL);
#if defined(__i386__)
    // The rest does not work when the stack is damaged, so this comes first.
    calls[0] = (void *)((ucontext_t *)context)->uc_mcontext.gregs[REG_EIP];
    backtrace_symbols_fd(calls, 1, 2);
#endif
    (void)info;
    (void)context;
    if (write(2, text, sizeof(text) - 1) > 0)
        backtrace_symbols_fd(calls, backtrace(calls, 32), 2);
    raise(number);
}

__attribute__((constructor)) static void LogCrashes(void)
{
    static const int crashes[] = {SIGSEGV, SIGFPE, SIGILL, SIGABRT, SIGBUS};
    struct sigaction action;
    void *unused;
    unsigned int i;
    // The first call loads a library, which must not happen inside the handler.
    backtrace(&unused, 1);
    memset(&action, 0, sizeof(action));
    action.sa_sigaction = LogCrash;
    action.sa_flags = SA_SIGINFO | SA_NODEFER;
    for (i = 0; i < sizeof(crashes) / sizeof(crashes[0]); i++)
        sigaction(crashes[i], &action, 0);
}
