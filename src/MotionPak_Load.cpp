#include "game/motion.h"

extern "C" {
extern int g_ArrayHeaderSize;
extern const char D_089BE4A0[1];
void *Mem_New(unsigned);
void *Heap3_NewTagged(unsigned, int);
void *PackFile_Load(void *, int, void *, int, void *, int, unsigned char);
int PackFile_GetCount(void *);
void *Heap_Get(int);
void *Heap_NewTaggedOrFail(void *, int, int, int, const char *, int);
void *func_0898854C(char *, int, int, void *(*)(void *), int);
void *func_089884F8(int, int, void *(*)(void *), int, void *(*)(unsigned), int, int);
void *Motion_Ctor(void *);
void *MotionPak_ArrayNew(unsigned);
void *PackFile_GetData(void *, int);
int Motion_Relocate(void *);
const char *PackFile_GetName(void *, int);
int atoi(const char *);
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
        r = (Motion *)func_0898854C((char *)(p + zd), n, sizeof(Motion), Motion_Ctor, 0);
    }
    return r;
}

extern "C" Res *MotionPak_Load(const char *name, unsigned char pooled)
{
    Res *r;
    if (pooled) {
        r = new (1) Res;
        r->file = PackFile_Load((void *)name, 0, 0, -1, 0, 0, pooled);
    } else {
        r = new Res;
        r->file = PackFile_Load((void *)name, 0, 0, -1, 0, 0, 0);
    }
    r->n = PackFile_GetCount(r->file);
    if (pooled)
        r->e = NewPool(r->n);
    else
        r->e = (Motion *)func_089884F8(r->n, sizeof(Motion), Motion_Ctor, 0, MotionPak_ArrayNew, 0, 0);
    for (int i = 0; i < r->n; i++) {
        void *p = PackFile_GetData(r->file, i);
        if (p) {
            r->e[i].data = p;
            Motion_Relocate(&r->e[i]);
            Motion *e = &r->e[i];
            e->id = atoi(PackFile_GetName(r->file, i));
        }
    }
    r->refCount = 1;
    return r;
}
