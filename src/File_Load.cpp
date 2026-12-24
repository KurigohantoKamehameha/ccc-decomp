#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/obj_file_funcs.h"

extern "C" {
typedef struct Entry {
    char pad00[0x6C];
    void (*freeFn)(void *);
} Entry;

extern const char D_089BE700[1];
void sceKernelDcacheWritebackRange(void *, int);

void *File_Load(const char *name, int flags, int *outSize, int heap, void *(*create)(int, int), void (*release)(void *))
{
    int size;
    void *p = ObjFile_FindDataByName(name, 1, outSize);
    if (!p) {
        int h = File_PickHeap(heap, (int)name);
        p = File_LoadDirect(name, flags, &size, h, (void *(*)(unsigned int, int))create, release);
        sceKernelDcacheWritebackRange(p, size);
        if (strstr(name, D_089BE700)) {
            Entry *e = (Entry *)ObjFile_CreatePackEntry(name, p, flags, size, h, create, release);
            if (e)
                e->freeFn = release;
        } else {
            Entry *e = (Entry *)ObjFile_CreateEntry(name, (int)p, flags, size, h);
            if (e)
                e->freeFn = release;
        }
        if (outSize)
            *outSize = size;
    }
    return p;
}
}
