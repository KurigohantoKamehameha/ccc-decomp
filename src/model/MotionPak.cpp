#include "game/motion_pak.h"
#include "game/chara_model_pak_globals.h"
#include "game/field_model_globals.h"
#include "game/file_funcs.h"
#include "game/heap3_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mem_globals.h"
#include "game/motion.h"
#include "game/motion_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/pack_file_funcs.h"

extern "C" {
void *func_0898854C(char *, int, int, void *(*)(void *), int);
void *func_089884F8(int, int, void *(*)(void *), int, void *(*)(unsigned), int, int);
void func_08988788(void *, int, int, void *, void *, int);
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

extern MotionPak *MotionPak_Load(const char *name, unsigned char pooled)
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
        r->e = (Motion *)func_089884F8(
            r->n, sizeof(Motion), (void *(*)(void *))Motion_Ctor, 0, (void *(*)(unsigned int))MotionPak_ArrayNew, 0, 0);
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

void MotionPak_Release(MotionPak *motionPak)
{
    if (!motionPak)
        return;
    if (motionPak->refCount == 1) {
        if (((char *)motionPak->motions)) {
            int i;
            for (i = 0; i < motionPak->count; i++)
                ((struct Motion *)((char *)motionPak->motions))[i].data = 0;
            func_08988788(((char *)motionPak->motions), -1, 8, Motion_Dtor, Heap3_Delete, 0);
            motionPak->motions = (void *)0;
        }
        if (motionPak->file) {
            File_Free(*(void **)motionPak->file);
            Mem_Free(motionPak->file);
        }
        Mem_Free(motionPak);
    } else if (motionPak->refCount > 1)
        motionPak->refCount--;
}

void MotionPak_Relocate(MotionPak *motionPak)
{
    int i;
    if (motionPak == 0)
        return;
    for (i = 0; i < motionPak->count; i++) {
        int k = (int)PackFile_GetData((ObjFilePack *)motionPak->file, i);
        if (k) {
            Motion *e;
            ((Motion *)motionPak->motions)[i].data = (void *)k;
            Motion_Relocate(&((Motion *)motionPak->motions)[i]);
            e = &((Motion *)motionPak->motions)[i];
            e->id = atoi(PackFile_GetName((ObjFilePack *)motionPak->file, i));
        }
    }
}

MotionPak *MotionPak_AddRef(MotionPak *motionPak)
{
    if (motionPak)
        motionPak->refCount++;
    return motionPak;
}

int MotionPak_ArrayNew(int p0)
{
    int r0 = (int)Heap_Get(0x3);
    int r1 = (int)Heap_NewOrFail((void *)r0, p0, 0x24, 0x10, (const char *)(&D_089BDAE0), 0x9D);
    return r1;
}
