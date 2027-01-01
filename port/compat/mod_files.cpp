#include "game/addr.h"
#include "mod_files.h"

#include "../psp/mods.h"

#include "game/file_funcs.h"
#include "game/file_globals.h"
#include "game/libc_funcs.h"


extern "C" {
int func_08972DA0(Addr binder, Addr path, Addr size);
int func_0897AF9C(void *loader, int binder, Addr path, long long offset, long long size, Addr to, long long room);
void func_0897C300(void *loader, int *state);
void func_0896E640(void);
int sceKernelDelayThread(unsigned int);
}

// As File_LoadDirect does. Its loader is free here, because sizes are asked for before a file is loaded.
static bool LoadOriginal(int binder, const char *name, void *to, long long size)
{
    int state = CRI_LOADER_STOPPED;
    void *loader = (void *)AS_POINTER(g_FileLoader);
    if (func_0897AF9C(loader, binder, (int)(Addr)name, 0, size, (int)(Addr)to, size))
        return false;
    while (state != CRI_LOADER_COMPLETE && state != CRI_LOADER_ERROR) {
        func_0896E640();
        sceKernelDelayThread(1000);
        func_0897C300(loader, &state);
    }
    return state == CRI_LOADER_COMPLETE;
}

static void BuildPack(int binder, const char *name)
{
    long long size;
    PlatformFile *file;
    const uint8_t *memory = 0;
    uint8_t *data;
    bool isLoaded;
    // One mod can bring the whole pack and another one a file for it.
    bool isFromMod = Mods_Open(name, &file, &memory, (int64_t *)&size) != 0;
    if (!isFromMod && func_08972DA0(binder, (int)(Addr)name, (int)(Addr)&size))
        return;
    // The game's loader keeps the address in 4 bytes.
    data = (uint8_t *)Platform_NewLowMemory((size_t)size + 1);
    if (memory) {
        isLoaded = data != 0;
        if (isLoaded)
            memcpy(data, memory, (size_t)size);
        Mods_CloseMemory(memory);
    } else {
        isLoaded = data && (isFromMod ? Platform_ReadAt(file, 0, data, (int)size) == size : LoadOriginal(binder, name, data, size));
        if (isFromMod)
            Platform_Close(file);
    }
    if (isLoaded)
        Mods_BuildPack(name, data, (int)size);
    Platform_DeleteLowMemory(data, (size_t)size + 1);
}

long long ModFiles_GetSize(int binder, const char *name)
{
    if (!Mods_HasFile(name))
        return -1;
    if (Mods_NeedsPack(name))
        BuildPack(binder, name);
    return Mods_GetSize(name);
}

int ModFiles_GetPath(const char *name, char *path, unsigned int size)
{
    if (!Mods_HasFile(name) || strlen(name) + sizeof(MODS_DEVICE "/") > size)
        return 0;
    strcpy(path, MODS_DEVICE "/");
    strcat(path, name);
    return 1;
}
