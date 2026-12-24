#include "game/motion.h"
#include "game/heap3_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/motion_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/pack_file_funcs.h"
#include "game/chara_model_pak_globals.h"
#include "game/mem_globals.h"

extern "C" {
void *func_0898854C(char *, int, int, void *(*)(void *), int);
void *func_089884F8(int, int, void *(*)(void *), int, void *(*)(unsigned), int, int);
}

struct Res {
    void *file;
    Motion *e;
    int n;
    int refCount;

    static void *operator new(unsigned n) { return Mem_New(n); }

    static void *operator new(unsigned n, int k) { return Heap3_NewTagged(n, k); }
};

inline void *New(unsigned size)
{
    unsigned n = size;
    return Heap_NewTaggedOrFail(Heap_Get(3), n, 0x24, 0x10, D_089BE4A0, 0x9E);
}

inline Motion *NewPool(int c)
{
    Motion *r = 0;
    int n;
    int p = (int)New((n = c) * sizeof(Motion) + g_ArrayHeaderSize);
    if (p) {
        int zd = g_ArrayHeaderSize;
        r = (Motion *)func_0898854C((char *)(p + zd), n, sizeof(Motion), (void *(*)(void *))Motion_Ctor, 0);
    }
    return r;
}

extern "C" MotionPak *MotionPak_Load(const char *name, unsigned char pooled)
{
    Res *r;
    if (pooled) {
        r = new (1) Res;
        r->file = PackFile_Load(name, 0, 0, -1, 0, 0, pooled);
    } else {
        r = new Res;
        r->file = PackFile_Load(name, 0, 0, -1, 0, 0, 0);
    }
    r->n = PackFile_GetCount((ObjFilePack *)r->file);
    if (pooled)
        r->e = NewPool(r->n);
    else
        r->e = (Motion *)func_089884F8(r->n, sizeof(Motion), (void *(*)(void *))Motion_Ctor, 0, (void *(*)(unsigned int))MotionPak_ArrayNew, 0, 0);
    for (int i = 0; i < r->n; i++) {
        void *p = PackFile_GetData((ObjFilePack *)r->file, i);
        if (p) {
            r->e[i].data = p;
            Motion_Relocate(&r->e[i]);
            Motion *e = &r->e[i];
            e->id = atoi(PackFile_GetName((ObjFilePack *)r->file, i));
        }
    }
    r->refCount = 1;
    return (MotionPak *)r;
}
