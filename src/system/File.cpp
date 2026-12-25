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
extern const char D_089BE700[1];
void sceKernelDcacheWritebackRange(void *, int);
extern int func_08984870();
void func_0897C370(int, long long *);
extern void func_0897C1E8(int);
extern char D_089BE770[];
}

void File_SetHeapPicker(void *f)
{
    D_08A29A08 = f;
}

typedef long long s64;

void *File_LoadDirect(const char *path, int flags, int *out, int heap, void *(*get)(unsigned int, int), void *put)
{
    s64 size;
    int state;
    char buf[256];
    void *p;
    sprintf(buf, D_089BE6EC, path);
    if (Binder_GetFileSize((int)buf, (int)&size)) {
        return 0;
    }
    if ((flags & 0x20000) && get && put)
        p = get((unsigned int)size, 0x10);
    else if (flags & 4)
        p = Heap_NewTaggedOrFail(Heap_Get(heap), (unsigned int)size, 3, 0x10, D_089BE6B8, 0xFF);
    else
        p = Heap_NewOrFail(Heap_Get(heap), (unsigned int)size, 3, 0x10, D_089BE6B8, 0x107);
    Binder_LoadFile((void *)g_FileLoader, (int)buf, 0, size, (int)p, size);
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
    if (out)
        *out = (int)size;
    return p;
}

typedef struct Entry {
    char pad00[0x6C];
    void (*freeFn)(void *);
} Entry;

void *File_Load(const char *name, int flags, int *outSize, int heap, void *(*create)(int, int), void (*release)(void *))
{
    int size;
    void *p = ObjFile_FindDataByName(name, 1, outSize);
    if (!p) {
        int h = File_PickHeap(heap, (int)name);
        p = File_LoadDirect(name, flags, &size, h, (void *(*)(unsigned int, int))create, release);
        sceKernelDcacheWritebackRange(p, size);
        if (strstr(name, D_089BE700)) {
            Entry *entry = (Entry *)ObjFile_CreatePackEntry(name, p, flags, size, h, create, release);
            if (entry)
                entry->freeFn = release;
        } else {
            Entry *entry = (Entry *)ObjFile_CreateEntry(name, (int)p, flags, size, h);
            if (entry)
                entry->freeFn = release;
        }
        if (outSize)
            *outSize = size;
    }
    return p;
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

int File_ReadAsync(int fd, const char *name, int c, int d, unsigned int e, int wait)
{
    char buf[256];
    long long r;
    int st;
    sprintf(buf, D_089BE6EC, name);
    if (Binder_LoadFile((void *)fd, (int)buf, d, e, c, e))
        return -1;
    if (!wait)
        return 1;
    for (;;) {
        func_0897C300((void *)fd, &st);
        if (st == 2)
            break;
        func_0896E640();
        sceKernelDelayThread(10000);
    }
    func_0897C370(fd, &r);
    return (int)r;
}

int File_GetReadSize(int x)
{
    long long v;
    int st;
    func_0897C300((void *)x, &st);
    if (st == 2) {
        func_0897C370(x, &v);
        return (int)v;
    }
    return -1;
}

void File_WaitClose(int x)
{
    func_0897C1E8(x);
    for (;;) {
        int st;
        func_0897C300((void *)x, &st);
        if (!st)
            break;
        func_0896E640();
        sceKernelDelayThread(10000);
    }
}

typedef int (*Fn)(int);

int File_PickHeap(int a, int b)
{
    if (a == -1) {
        a = 3;
        if ((*(Fn *)&D_08A29A08))
            a = (*(Fn *)&D_08A29A08)(b);
    }
    return a;
}

void File_NewBuffer(FileBuffer *fileBuffer, unsigned int size)
{
    Heap_NewOrFail(Heap_Get(fileBuffer->heapId), size, 3, fileBuffer->alignment, D_089BE770, 0x120);
}

void File_FreeBuffer(FileBuffer *fileBuffer, void *p)
{
    Heap_FreeOrFail(Heap_Get(fileBuffer->heapId), p);
}
