#include "game/ref.h"
#include "game/addr.h"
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
#include "game/new_size.h"
#include "game/pack_file_funcs.h"

extern "C" {
void *func_0898854C(char *, int, int, void *(*)(void *), int);
void *func_089884F8(int, int, void *(*)(void *), int, void *(*)(unsigned), int, int);
void func_08988788(void *, int, int, void *, void *, int);
}

struct MotionPakNew : MotionPak {
    static void *operator new(NewSize n) { return Mem_New(n); }

    static void *operator new(NewSize n, int k) { return Heap3_NewTagged(n, k); }
};

inline void *New(unsigned size)
{
    unsigned n = size;
    return Heap_NewTaggedOrFail(
        Heap_Get(HEAP_GAME), n, 0x24, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9E);
}

inline Motion *NewPool(int c)
{
    Motion *motion = 0;
    int n;
    Addr p = (Addr)New((n = c) * sizeof(Motion) + g_ArrayHeaderSize);
    if (p) {
        int zd = g_ArrayHeaderSize;
        motion = (Motion *)func_0898854C((char *)(p + zd), n, sizeof(Motion), (void *(*)(void *))Motion_Ctor, 0);
    }
    return motion;
}

MotionPak *MotionPak_Load(const char *name, unsigned char pooled)
{
    MotionPakNew *res;
    if (pooled) {
        res = new (1) MotionPakNew;
        res->file = PackFile_Load(name, 0, 0, -1, 0, 0, pooled);
    } else {
        res = new MotionPakNew;
        res->file = PackFile_Load(name, 0, 0, -1, 0, 0, 0);
    }
    res->count = PackFile_GetCount((ObjFilePack *)res->file);
    if (pooled)
        res->motions = NewPool(res->count);
    else
        res->motions = (Motion *)func_089884F8(res->count, sizeof(Motion), (void *(*)(void *))Motion_Ctor, 0,
            (void *(*)(unsigned int))MotionPak_ArrayNew, 0, 0);
    for (int i = 0; i < res->count; i++) {
        void *p = PackFile_GetData((ObjFilePack *)res->file, i);
        if (p) {
            ((Motion *)res->motions)[i].data = p;
            Motion_Relocate(&((Motion *)res->motions)[i]);
            Motion *motion = &((Motion *)res->motions)[i];
            motion->id = atoi(PackFile_GetName((ObjFilePack *)res->file, i));
        }
    }
    res->refCount = 1;
    return res;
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
            motionPak->motions = 0;
        }
        if (motionPak->file) {
            File_Free(*(REF(void) *)motionPak->file);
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
        Addr data = (Addr)PackFile_GetData((ObjFilePack *)motionPak->file, i);
        if (data) {
            Motion *motion;
            ((Motion *)motionPak->motions)[i].data = (void *)data;
            Motion_Relocate(&((Motion *)motionPak->motions)[i]);
            motion = &((Motion *)motionPak->motions)[i];
            motion->id = atoi(PackFile_GetName((ObjFilePack *)motionPak->file, i));
        }
    }
}

MotionPak *MotionPak_AddRef(MotionPak *motionPak)
{
    if (motionPak)
        motionPak->refCount++;
    return motionPak;
}

Addr MotionPak_ArrayNew(int p0)
{
    Addr r0 = (Addr)Heap_Get(HEAP_GAME);
    Addr r1 = (Addr)Heap_NewOrFail(
        (void *)r0, p0, 0x24, 0x10, (const char *)("p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h"), 0x9D);
    return r1;
}
