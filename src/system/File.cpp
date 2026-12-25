#include "game/binder_funcs.h"
#include "game/file_buffer.h"
#include "game/file_funcs.h"
#include "game/file_globals.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_link_funcs.h"
#include "game/obj_file.h"
#include "game/obj_file_funcs.h"
#include "game/obj_file_globals.h"
#include "game/pack_file_funcs.h"

extern "C" {
void func_0897C300(void *, int *);
void func_0896E640(void);
void sceKernelDelayThread(int);
void sceKernelCheckCallback(void);
void sceKernelDcacheWritebackRange(void *, int);
extern int func_08984870();
void func_0897C370(int, long long *);
extern void func_0897C1E8(int);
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
    if (Binder_GetFileSize((int)buf, (int)&size)) {
        return 0;
    }
    if ((flags & 0x20000) && get && put)
        buffer = get((unsigned int)size, 0x10);
    else if (flags & 4)
        buffer = Heap_NewTaggedOrFail(
            Heap_Get(heap), (unsigned int)size, 3, 0x10, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0xFF);
    else
        buffer = Heap_NewOrFail(
            Heap_Get(heap), (unsigned int)size, 3, 0x10, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x107);
    Binder_LoadFile((void *)g_FileLoader, (int)buf, 0, size, (int)buffer, size);
    for (;;) {
        func_0897C300((void *)g_FileLoader, &state);
        if (state == 2)
            break;
        if (state == 3) {
            return 0;
        }
        func_0896E640();
        sceKernelDelayThread(10000);
        sceKernelCheckCallback();
    }
    if (outSize)
        *outSize = (int)size;
    return buffer;
}

void *File_Load(const char *name, int flags, int *outSize, int heap, void *(*create)(int, int), void (*release)(void *))
{
    int size;
    void *data = ObjFile_FindDataByName(name, 1, outSize);
    if (!data) {
        int h = File_PickHeap(heap, (int)name);
        data = File_LoadDirect(name, flags, &size, h, (void *(*)(unsigned int, int))create, release);
        sceKernelDcacheWritebackRange(data, size);
        if (strstr(name, ".pak")) {
            ObjFileEntry *entry = ObjFile_CreatePackEntry(name, data, flags, size, h, create, release);
            if (entry)
                entry->freeFn = release;
        } else {
            ObjFileEntry *entry = ObjFile_CreateEntry(name, (int)data, flags, size, h);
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
        if (entry->flags & 1) {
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
                ListLink_Dtor(entry, 0);
                Heap_FreeOrFail(Heap_Get(3), entry);
            ret0:
                return 0;
            }
            return 1;
        }
        entry = entry->next;
    }
    return -1;
}

void File_DecodeText(void)
{
    func_08984870();
}

int File_ReadAsync(int fd, const char *name, int buffer, int offset, unsigned int size, int wait)
{
    char buf[256];
    long long readSize;
    int state;
    sprintf(buf, "%s", name);
    if (Binder_LoadFile((void *)fd, (int)buf, offset, size, buffer, size))
        return -1;
    if (!wait)
        return 1;
    for (;;) {
        func_0897C300((void *)fd, &state);
        if (state == 2)
            break;
        func_0896E640();
        sceKernelDelayThread(10000);
    }
    func_0897C370(fd, &readSize);
    return (int)readSize;
}

int File_GetReadSize(int loader)
{
    long long readSize;
    int state;
    func_0897C300((void *)loader, &state);
    if (state == 2) {
        func_0897C370(loader, &readSize);
        return (int)readSize;
    }
    return -1;
}

void File_WaitClose(int loader)
{
    func_0897C1E8(loader);
    for (;;) {
        int state;
        func_0897C300((void *)loader, &state);
        if (!state)
            break;
        func_0896E640();
        sceKernelDelayThread(10000);
    }
}

typedef int (*Fn)(int);

int File_PickHeap(int heap, int path)
{
    if (heap == -1) {
        heap = 3;
        if ((*(Fn *)&g_FileHeapPicker))
            heap = (*(Fn *)&g_FileHeapPicker)(path);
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
