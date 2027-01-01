// Files and threads through SDL3.
#include "system_sdl.h"

#include <SDL3/SDL.h>
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#else
#include "../common/crash.h"

#ifdef __APPLE__
#include <sys/sysctl.h>
#endif
#include <sys/utsname.h>
#endif

#define LOG_NAME "log.txt"
#define OLD_LOG_NAME "log-before.txt"

struct PlatformFile {
    SDL_IOStream *stream;
};

static int CanWriteTo(const char *folder)
{
    char path[1024];
    SDL_IOStream *stream;
    SDL_snprintf(path, sizeof(path), "%swrite-test", folder);
    stream = SDL_IOFromFile(path, "wb");
    if (!stream)
        return 0;
    SDL_CloseIO(stream);
    SDL_RemovePath(path);
    return 1;
}

#ifdef _WIN32
#define OWN_FOLDER "Fate Extra CCC/"

static int Has(const char *folder, const char *name)
{
    char path[1024];
    SDL_snprintf(path, sizeof(path), "%s%s", folder, name);
    return SDL_GetPathInfo(path, 0);
}

// The argument becomes 1 when something is in the folder that has nothing to do with the game.
static SDL_EnumerationResult SDLCALL LookAt(void *hasOthers, const char *folder, const char *name)
{
    static const char *const own[] = {"SDL3.dll", "READ ME.txt", "LICENSE.txt", "licenses", "desktop.ini"};
    WCHAR program[1024], *file;
    char programName[1024] = "";
    size_t i;
    (void)folder;
    if (GetModuleFileNameW(0, program, 1024) && (file = wcsrchr(program, L'\\')) != 0)
        WideCharToMultiByte(CP_UTF8, 0, file + 1, -1, programName, sizeof(programName), 0, 0);
    if (!SDL_strcasecmp(name, programName))
        return SDL_ENUM_CONTINUE;
    for (i = 0; i < SDL_arraysize(own); i++) {
        if (!SDL_strcasecmp(name, own[i]))
            return SDL_ENUM_CONTINUE;
    }
    *(int *)hasOthers = 1;
    return SDL_ENUM_SUCCESS;
}

// The program is a single file, which many start where the browser has put it. There the game gets a folder of its own.
static const char *FindOwnFolder(const char *base)
{
    static char own[1024];
    int hasOthers = 0;
    SDL_snprintf(own, sizeof(own), "%s" OWN_FOLDER, base);
    if (Has(base, "save") || Has(base, "data/PSP_GAME"))
        return base;
    if (!Has(base, OWN_FOLDER)) {
        SDL_EnumerateDirectory(base, LookAt, &hasOthers);
        if (!hasOthers || !CanWriteTo(base) || !SDL_CreateDirectory(own))
            return base;
    }
    return own;
}
#endif

// Next to the program, wherever it is started from. An installed program may not write there, so it uses the player's own folder.
static const char *FindHome(void)
{
    const char *base = SDL_GetBasePath();
    const char *own;
    char path[1024];
    if (!base)
        return "";
#ifdef _WIN32
    base = FindOwnFolder(base);
#elif defined(__APPLE__)
    // A finished app must not change, and the system may start it from a copy.
    if (SDL_strstr(base, ".app/")) {
        own = SDL_GetPrefPath(0, "Fate Extra CCC");
        return own ? own : base;
    }
#endif
    SDL_snprintf(path, sizeof(path), "%ssave", base);
    if (SDL_GetPathInfo(path, 0) || CanWriteTo(base))
        return base;
    own = SDL_GetPrefPath(0, "fate-extra-ccc");
    return own ? own : base;
}

static const char *GetHome(void)
{
    static const char *home;
    if (!home)
        home = FindHome();
    return home;
}

void System_GetPath(char *out, size_t size, PlatformFolder folder, const char *path)
{
    static const char *const names[] = {"data", "save", "mods", "pictures", "modding"};
    static const char *const variables[] = {"CCC_DATA_FOLDER", "CCC_SAVE_FOLDER", "CCC_MODS_FOLDER", "CCC_PICTURES_FOLDER",
        "CCC_MODDING_FOLDER"};
    const char *root = folder == PLATFORM_FOLDER_NONE ? 0 : SDL_getenv(variables[folder]);
    if (folder == PLATFORM_FOLDER_NONE)
        SDL_strlcpy(out, path, size);
    else if (root)
        SDL_snprintf(out, size, "%s/%s", root, path);
    else
        SDL_snprintf(out, size, "%s%s/%s", GetHome(), names[folder], path);
}

void System_GetHomePath(char *out, size_t size, const char *path)
{
    SDL_snprintf(out, size, "%s%s", GetHome(), path);
}

void System_MakeParentFolder(const char *path)
{
    char parent[1024];
    char *slash;
    SDL_strlcpy(parent, path, sizeof(parent));
    slash = SDL_strrchr(parent, '/');
    if (!slash)
        return;
    *slash = 0;
    SDL_CreateDirectory(parent);
}

// Besides the terminal, where the messages would be lost
static FILE *s_Log;

static void SDLCALL WriteLog(void *data, int category, SDL_LogPriority priority, const char *text)
{
    (void)data;
    (void)category;
    (void)priority;
    fprintf(stderr, "%s\n", text);
    fflush(stderr);
    if (s_Log) {
        fprintf(s_Log, "%s\n", text);
        fflush(s_Log);
    }
}

void Platform_GetSystemName(char *name, int size)
{
#ifdef _WIN32
    // The usual functions give every program the version that it was made for.
    typedef LONG(WINAPI * GetVersionFunction)(OSVERSIONINFOW *);
    OSVERSIONINFOW version = {sizeof(version)};
    const HMODULE system = GetModuleHandleW(L"ntdll.dll");
    const GetVersionFunction get = (GetVersionFunction)(void *)GetProcAddress(system, "RtlGetVersion");
    if (get)
        get(&version);
    SDL_snprintf(name, size, "Windows %lu.%lu.%lu%s", version.dwMajorVersion, version.dwMinorVersion, version.dwBuildNumber,
        GetProcAddress(system, "wine_get_version") ? ", Wine" : "");
#elif defined(__APPLE__)
    char version[32] = "";
    size_t length = sizeof(version) - 1;
    struct utsname system;
    uname(&system);
    sysctlbyname("kern.osproductversion", version, &length, 0, 0);
    SDL_snprintf(name, size, "macOS %s %s", version, system.machine);
#else
    struct utsname system;
    uname(&system);
    SDL_snprintf(name, size, "%s %s %s", system.sysname, system.release, system.machine);
#endif
}

void System_StartLog(void)
{
#ifdef _WIN32
    const HANDLE terminal = GetStdHandle(STD_ERROR_HANDLE);
    // After a crash the log of that time is needed.
    Platform_Rename(PLATFORM_FOLDER_SAVE, LOG_NAME, OLD_LOG_NAME);
    if (!terminal || terminal == INVALID_HANDLE_VALUE) {
        char path[1024];
        WCHAR name[1024];
        System_GetPath(path, sizeof(path), PLATFORM_FOLDER_SAVE, LOG_NAME);
        System_MakeParentFolder(path);
        if (MultiByteToWideChar(CP_UTF8, 0, path, -1, name, 1024))
            _wfreopen(name, L"w", stderr);
    }
#else
    char path[1024];
    Platform_Rename(PLATFORM_FOLDER_SAVE, LOG_NAME, OLD_LOG_NAME);
    System_GetPath(path, sizeof(path), PLATFORM_FOLDER_SAVE, LOG_NAME);
    System_MakeParentFolder(path);
    s_Log = fopen(path, "w");
    if (s_Log)
        Crash_SetFile(fileno(s_Log));
#endif
    SDL_SetLogOutputFunction(WriteLog, 0);
}

PlatformFile *Platform_Open(PlatformFolder folder, const char *path, int forWriting)
{
    char full[1024];
    SDL_PathInfo info;
    SDL_IOStream *stream;
    PlatformFile *file;
    System_GetPath(full, sizeof(full), folder, path);
    if (forWriting)
        System_MakeParentFolder(full);
    else if (!SDL_GetPathInfo(full, &info) || info.type != SDL_PATHTYPE_FILE)
        return 0;
    stream = SDL_IOFromFile(full, forWriting ? "wb" : "rb");
    if (!stream)
        return 0;
    file = SDL_malloc(sizeof(*file));
    file->stream = stream;
    return file;
}

int64_t Platform_GetSize(PlatformFile *file)
{
    return SDL_GetIOSize(file->stream);
}

int Platform_ReadAt(PlatformFile *file, int64_t offset, void *to, int size)
{
    int done = 0;
    if (SDL_SeekIO(file->stream, offset, SDL_IO_SEEK_SET) < 0)
        return -1;
    while (done < size) {
        size_t got = SDL_ReadIO(file->stream, (char *)to + done, size - done);
        if (!got)
            break;
        done += (int)got;
    }
    return done;
}

int Platform_Write(PlatformFile *file, const void *from, int size)
{
    return (int)SDL_WriteIO(file->stream, from, size);
}

int Platform_Close(PlatformFile *file)
{
    int isWritten = SDL_CloseIO(file->stream);
    SDL_free(file);
    return isWritten;
}

int Platform_Rename(PlatformFolder folder, const char *from, const char *to)
{
    char fullFrom[1024];
    char fullTo[1024];
    System_GetPath(fullFrom, sizeof(fullFrom), folder, from);
    System_GetPath(fullTo, sizeof(fullTo), folder, to);
    System_MakeParentFolder(fullTo);
    return SDL_RenamePath(fullFrom, fullTo);
}

// In an address, everything but plain letters, digits and a few signs is written as numbers.
static void WriteAddress(char *out, size_t size, const char *path)
{
    size_t length = SDL_strlcpy(out, *path == '/' ? "file://" : "file:///", size);
    for (; *path && length + 4 < size; path++) {
        const unsigned char sign = (unsigned char)*path;
        if (SDL_isalnum(sign) || SDL_strchr("/:-_.~", sign))
            out[length++] = (char)sign;
        else if (sign == '\\')
            out[length++] = '/';
        else
            length += SDL_snprintf(out + length, size - length, "%%%02X", sign);
    }
    out[length] = 0;
}

void Platform_ShowFolder(PlatformFolder folder)
{
    char full[1024];
    char address[3100];
    System_GetPath(full, sizeof(full), folder, "");
    SDL_CreateDirectory(full);
    WriteAddress(address, sizeof(address), full);
    if (!SDL_OpenURL(address))
        Platform_Log(SDL_GetError());
}

int Platform_Remove(PlatformFolder folder, const char *path)
{
    char full[1024];
    System_GetPath(full, sizeof(full), folder, path);
    return SDL_RemovePath(full);
}

typedef struct FolderList {
    void (*take)(void *argument, const char *name, int isFolder);
    void *argument;
} FolderList;

static SDL_EnumerationResult SDLCALL TakeEntry(void *argument, const char *folder, const char *name)
{
    const FolderList *list = argument;
    char full[1024];
    SDL_PathInfo info;
    SDL_snprintf(full, sizeof(full), "%s%s", folder, name);
    if (SDL_GetPathInfo(full, &info))
        list->take(list->argument, name, info.type == SDL_PATHTYPE_DIRECTORY);
    return SDL_ENUM_CONTINUE;
}

void Platform_ListFolder(
    PlatformFolder folder, const char *path, void (*take)(void *argument, const char *name, int isFolder), void *argument)
{
    FolderList list = {take, argument};
    char full[1024];
    System_GetPath(full, sizeof(full), folder, path);
    SDL_EnumerateDirectory(full, TakeEntry, &list);
}

// 64-bit programs start their threads in common/low_threads.c.
#if __SIZEOF_POINTER__ == 4
typedef struct ThreadStart {
    void (*entry)(void *);
    void *argument;
} ThreadStart;

static int SDLCALL RunThread(void *argument)
{
    ThreadStart start = *(ThreadStart *)argument;
    SDL_free(argument);
    start.entry(start.argument);
    return 0;
}

int Platform_StartThread(void (*entry)(void *), void *argument, int stackSize)
{
    SDL_PropertiesID properties = SDL_CreateProperties();
    ThreadStart *start = SDL_malloc(sizeof(*start));
    SDL_Thread *thread;
    start->entry = entry;
    start->argument = argument;
    SDL_SetPointerProperty(properties, SDL_PROP_THREAD_CREATE_ENTRY_FUNCTION_POINTER, (void *)RunThread);
    SDL_SetPointerProperty(properties, SDL_PROP_THREAD_CREATE_USERDATA_POINTER, start);
    SDL_SetStringProperty(properties, SDL_PROP_THREAD_CREATE_NAME_STRING, "game");
    SDL_SetNumberProperty(properties, SDL_PROP_THREAD_CREATE_STACKSIZE_NUMBER, stackSize);
    thread = SDL_CreateThreadWithProperties(properties);
    SDL_DestroyProperties(properties);
    SDL_DetachThread(thread);
    return thread != 0;
}
#endif

int Platform_GetCoreCount(void)
{
    return SDL_GetNumLogicalCPUCores();
}

struct PlatformSignal {
    SDL_Semaphore *semaphore;
};

PlatformSignal *Platform_NewSignal(void)
{
    PlatformSignal *signal = SDL_malloc(sizeof(*signal));
    signal->semaphore = SDL_CreateSemaphore(0);
    return signal;
}

void Platform_RaiseSignal(PlatformSignal *signal)
{
    SDL_SignalSemaphore(signal->semaphore);
}

void Platform_WaitSignal(PlatformSignal *signal)
{
    SDL_WaitSemaphore(signal->semaphore);
}

void Platform_DeleteSignal(PlatformSignal *signal)
{
    SDL_DestroySemaphore(signal->semaphore);
    SDL_free(signal);
}
