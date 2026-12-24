#include "game/binder_funcs.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/file_globals.h"
#include "game/obj_file_globals.h"

typedef long long s64;
extern "C" {
void func_0897C300(void *, int *);
void func_0896E640(void);
void sceKernelDelayThread(int);
void sceKernelCheckCallback(void);
extern s64 D_089BE6F8[1];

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
}
