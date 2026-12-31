// Files and threads through SDL3.
#include "system_sdl.h"

#include <SDL3/SDL.h>

struct PlatformFile {
    SDL_IOStream *stream;
};

// The folders lie next to the program, wherever it is started from.
void System_GetPath(char *out, size_t size, PlatformFolder folder, const char *path)
{
    static const char *const names[] = {"data", "save", "mods", "pictures"};
    static const char *const variables[] = {"CCC_DATA_FOLDER", "CCC_SAVE_FOLDER", "CCC_MODS_FOLDER", "CCC_PICTURES_FOLDER"};
    const char *root = folder == PLATFORM_FOLDER_NONE ? 0 : SDL_getenv(variables[folder]);
    const char *base = SDL_GetBasePath();
    if (folder == PLATFORM_FOLDER_NONE)
        SDL_strlcpy(out, path, size);
    else if (root)
        SDL_snprintf(out, size, "%s/%s", root, path);
    else
        SDL_snprintf(out, size, "%s%s/%s", base ? base : "", names[folder], path);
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
    return SDL_RenamePath(fullFrom, fullTo);
}

void Platform_ShowFolder(PlatformFolder folder)
{
    char full[1024];
    char address[1100];
    System_GetPath(full, sizeof(full), folder, "");
    SDL_CreateDirectory(full);
    SDL_snprintf(address, sizeof(address), "file:///%s", full[0] == '/' ? full + 1 : full);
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
