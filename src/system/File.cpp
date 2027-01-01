#include "game/ref.h"
#include "game/addr.h"
#include "game/binder_funcs.h"
#include "game/chunk_funcs.h"
#include "game/file_buffer.h"
#include "game/file_funcs.h"
#include "game/file_globals.h"
#include "game/file_ref.h"
#include "game/file_sys_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_link_funcs.h"
#include "game/mem_file_funcs.h"
#include "game/obj_file.h"
#include "game/obj_file_funcs.h"
#include "game/obj_file_globals.h"
#include "game/pack_file_funcs.h"
#include "game/psp_funcs.h"
#ifdef CCC_BIG_ENDIAN
#include "turn.h"
#endif

extern "C" {
extern REF(void) g_FileSysWork;
extern int g_PowerCallbackId;
int sceUmdCheckMedium(void);
int sceUmdWaitDriveStatCB(int, int);
int sceUmdActivate(int, const char *);
int scePowerRegisterCallback(int, int);
void func_089848B0(void *);
int func_08979D34(void);
int func_0897AA14(int *);
void func_0897C300(void *, int *);
void func_0896E640(void);
void sceKernelDelayThread(int);
void sceKernelCheckCallback(void);
extern Addr func_08984870(int, int, int);
#ifdef CCC_PORT
void Psp_LogError(const char *text);
#endif
void func_0897C370(Addr, long long *);
extern void func_0897C1E8(Addr);
}

typedef struct Hdr {
    int id;
    int size;
} Hdr;

const void *Chunk_Find(void *blockArg, Addr id)
{
    FileRef *block = (FileRef *)blockArg;
    FileRef *blk;
    unsigned int offset = 0;
    char *cursor = (char *)block->data;
    blk = block;
    if (cursor) {
        do {
            Hdr *header = (Hdr *)cursor;
            int step;
            if (header->id == id)
                return cursor + 8;
            step = header->size + 8;
            offset += step;
            cursor += step;
        } while (blk->size - 8 > offset);
    }
    return 0;
}

typedef struct FsConfig {
    int threadModel, numBinders, numLoaders, numGroupLoaders, numStdioHandles, numInstallers, maxBinds, maxFiles,
        maxPath;
} FsConfig;

extern "C" {
int func_0896DDD4(FsConfig *, int *);
int func_0896DF80(FsConfig *, void *, int);
}

void FileSys_Init(void)
{
    FsConfig config;
    int size;
    if (sceUmdCheckMedium() == 0)
        sceUmdWaitDriveStatCB(2, 0);
    sceUmdActivate(1, "disc0:");
    sceUmdWaitDriveStatCB(0x20, 0);
    func_089848B0(File_DecodeText);
    memset(&config, 0, sizeof(config));
    config.threadModel = 0;
    config.numBinders = 2;
    config.numLoaders = 4;
    config.numGroupLoaders = 2;
    config.numStdioHandles = 4;
    config.maxBinds = 2;
    config.maxFiles = 4;
    config.maxPath = 0x80;
    func_0896DDD4(&config, &size);
    g_FileSysWork =
        Heap_NewOrFail(Heap_Get(HEAP_GAME), size, 3, 0x10, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x6C);
    func_0896DF80(&config, g_FileSysWork, size);
    g_PowerCallbackId = scePowerRegisterCallback(-1, func_08979D34());
    Binder_Init();
    Binder_UseSavedData(1);
    Binder_WaitSwitch();
    Binder_UseSavedData(0);
    func_0897AA14(&g_FileLoader);
}

void File_SetHeapPicker(void *picker)
{
    g_FileHeapPicker = picker;
}

typedef long long s64;

void *File_LoadDirect(const char *path, int flags, int *outSize, int heap, void *(*get)(unsigned int, int), void *put)
{
    s64 size;
    int state;
    char buf[256];
    void *buffer;
    sprintf(buf, "%s", path);
    if (Binder_GetFileSize((Addr)buf, (Addr)&size)) {
        return 0;
    }
    if ((flags & FILE_CUSTOM_MEMORY) && get && put)
        buffer = get((unsigned int)size, 0x10);
    else if (flags & FILE_AT_HEAP_END)
        buffer = Heap_NewTaggedOrFail(
            Heap_Get(heap), (unsigned int)size, 3, 0x10, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0xFF);
    else
        buffer = Heap_NewOrFail(
            Heap_Get(heap), (unsigned int)size, 3, 0x10, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x107);
    Binder_LoadFile((void *)AS_POINTER(g_FileLoader), (Addr)buf, 0, size, (Addr)buffer, size);
    for (;;) {
        func_0897C300((void *)AS_POINTER(g_FileLoader), &state);
        if (state == CRI_LOADER_COMPLETE)
            break;
        if (state == CRI_LOADER_ERROR) {
            return 0;
        }
        func_0896E640();
        sceKernelDelayThread(10000);
        sceKernelCheckCallback();
    }
#ifdef CCC_BIG_ENDIAN
    Turn_File(path, buffer, (int)size);
#endif
    if (outSize)
        *outSize = (int)size;
    return buffer;
}

void *File_Load(const char *name, int flags, int *outSize, int heap, void *(*create)(int, int), void (*release)(void *))
{
    int size;
    void *data = ObjFile_FindDataByName(name, 1, outSize);
    if (!data) {
        int h = File_PickHeap(heap, (Addr)name);
        data = File_LoadDirect(name, flags, &size, h, (void *(*)(unsigned int, int))create, release);
        sceKernelDcacheWritebackRange(data, size);
        if (strstr(name, ".pak")) {
            ObjFileEntry *entry = ObjFile_CreatePackEntry(name, data, flags, size, h, create, release);
            if (entry)
                entry->freeFn = release;
        } else {
            ObjFileEntry *entry = ObjFile_CreateEntry(name, (Addr)data, flags, size, h);
            if (entry)
                entry->freeFn = release;
        }
        if (outSize)
            *outSize = size;
    }
    return data;
}

int File_Free(void *ptr)
{
    ObjFileEntry *entry = g_ObjFileList.first;
    while (entry) {
        if (entry->flags & FILE_IS_PACK) {
            int i;
            for (i = 0; i < entry->pack.count; i++) {
                if (ptr == PackFile_GetData(&entry->pack, i)) {
                    entry->packRefs[i]--;
                    if (entry->packRefs[i] == 0)
                        goto ret0;
                    return 1;
                }
            }
        } else if (ptr == entry->source.data) {
            entry->refs--;
            if (entry->refs == 0) {
                Heap_FreeOrFail(Heap_Get(entry->heap), ptr);
                ListLink_Remove((ListLink *)entry);
                ListLink_Dtor((ListLink *)entry, 0);
                Heap_FreeOrFail(Heap_Get(HEAP_GAME), entry);
            ret0:
                return 0;
            }
            return 1;
        }
        entry = entry->next;
    }
    return -1;
}

void File_DecodeText(int format, int a, int b)
{
#ifdef CCC_PORT
    Psp_LogError((const char *)func_08984870(format, a, b));
#else
    func_08984870(format, a, b);
#endif
}

int File_ReadAsync(Addr fd, const char *name, Addr buffer, int offset, unsigned int size, int wait)
{
    char buf[256];
    long long readSize;
    int state;
    sprintf(buf, "%s", name);
    if (Binder_LoadFile((void *)fd, (Addr)buf, offset, size, buffer, size))
        return -1;
    if (!wait)
        return 1;
    for (;;) {
        func_0897C300((void *)fd, &state);
        if (state == CRI_LOADER_COMPLETE)
            break;
        func_0896E640();
        sceKernelDelayThread(10000);
    }
    func_0897C370(fd, &readSize);
    return (int)readSize;
}

int File_GetReadSize(Addr loader)
{
    long long readSize;
    int state;
    func_0897C300((void *)loader, &state);
    if (state == CRI_LOADER_COMPLETE) {
        func_0897C370(loader, &readSize);
        return (int)readSize;
    }
    return -1;
}

void File_WaitClose(Addr loader)
{
    func_0897C1E8(loader);
    for (;;) {
        int state;
        func_0897C300((void *)loader, &state);
        if (state == CRI_LOADER_STOPPED)
            break;
        func_0896E640();
        sceKernelDelayThread(10000);
    }
}

typedef int (*Fn)(Addr);

int File_PickHeap(int heap, Addr path)
{
    if (heap == -1) {
        heap = HEAP_GAME;
        if (g_FileHeapPicker)
            heap = ((Fn)g_FileHeapPicker)(path);
    }
    return heap;
}

void File_NewBuffer(FileBuffer *fileBuffer, unsigned int size)
{
    Heap_NewOrFail(Heap_Get(fileBuffer->heapId), size, 3, fileBuffer->alignment,
        "p:/Game2/Fate/Fate/IePSPlib/System/IePSPFile.cpp", 0x120);
}

void File_FreeBuffer(FileBuffer *fileBuffer, void *ptr)
{
    Heap_FreeOrFail(Heap_Get(fileBuffer->heapId), ptr);
}

unsigned int MemFile_Read(int data, unsigned int fileSize, unsigned char *dst, int offset, unsigned int size)
{
    unsigned int new_var;
    void *src;
    if (data == 0) {
        return 0;
    }
    src = (void *)AS_POINTER(data + offset);
    if (fileSize < (offset + size)) {
        new_var = fileSize;
        size = size - ((offset + size) - new_var);
    }
    memcpy(dst, src, size);
    return size;
}
