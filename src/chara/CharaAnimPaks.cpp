#include "game/chara_anim_paks.h"
#include "game/anim_arc_entry_funcs.h"
#include "game/anim_arc_funcs.h"
#include "game/anim_arc_header_funcs.h"
#include "game/array_funcs.h"
#include "game/chara_anim_paks_funcs.h"
#include "game/chara_anim_paks_globals.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/material_anim.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/mem_globals.h"
#include "game/str_funcs.h"

extern "C" {
extern MaterialAnim *func_089884F8(int, int, void (*)(void *), int, void *(*)(unsigned int), int, int);
extern const char s_fmt_04d[1];
}

CharaAnimPaks *CharaAnimPaks_Ctor(CharaAnimPaks *paks)
{
    paks->file = 0;
    paks->anims = 0;
    paks->count = 0;
    return paks;
}

void CharaAnimPaks_Dtor(CharaAnimPaks *paks, int p1)
{
    if (paks == 0) {
        return;
    }
    CharaAnimPaks_Release(paks);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)(paks));
}

struct E {
    int a, b, c;
    ~E();

    void operator delete[](void *p) { CharaAnimPaks_Delete(p); }
};

inline E *Data(CharaAnimPaks *paks)
{
    if (((E *)paks->anims))
        return ((E *)paks->anims);
    return 0;
}

void CharaAnimPaks_Release(CharaAnimPaks *paks)
{
    if (((E *)paks->anims)) {
        delete[] Data(paks);
        paks->anims = 0;
    }
    paks->count = 0;
    paks->file = 0;
}

void CharaAnimPaks_UpdateStub(CharaAnimPaks *paks)
{
}

struct MaterialAnim;

struct Dir {
    int v[8];
    Dir();
    ~Dir();
};

struct Entry {
    int a;
    char name[0x7C];
    Entry();
    ~Entry();
};

inline Dir::Dir()
{
    AnimArcHeader_Ctor((int *)this);
}

inline Dir::~Dir()
{
    AnimArcHeader_Dtor(this, 2);
}

inline Entry::Entry()
{
    AnimArcEntry_Ctor((int *)this);
}

inline Entry::~Entry()
{
    AnimArcEntry_Dtor(this, 2);
}

MaterialAnim *CharaAnimPaks_Find(CharaAnimPaks *paks, int id)
{
    if (!(*(int *)&paks->file))
        return 0;
    Dir st;
    if (!AnimArc_ReadHeader((const void *)(*(int *)&paks->file), &st))
        return 0;
    char name[8];
    memset(name, 0, 8);
    sprintf(name, s_fmt_04d, id);
    int n = CharaAnimPaks_GetCount(paks);
    for (int i = 0; i < n; i++) {
        Entry e;
        if (AnimArc_GetEntry((void *)(*(int *)&paks->file), &e, i)) {
            char *p = Str_FindLastChar(e.name, '/');
            if (p && !strncmp(name, p + 1, 4))
                return (MaterialAnim *)(&((CharaAnim *)paks->anims)[i]);
        }
    }
    return 0;
}

int CharaAnimPaks_GetCount(CharaAnimPaks *paks)
{
    return paks->count;
}

int CharaAnimPaks_New(int p0)
{
    int r0 = (int)Heap_Get(0x3);
    int r1 = (int)Heap_NewOrFail(
        (void *)r0, p0, 0x25, 0x10, (const char *)("p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h"), 0x9D);
    return r1;
}

void CharaAnimPaks_Delete(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}

inline void *New(unsigned int z)
{
    return Heap_NewOrFail(Heap_Get(3), z, 0x25, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9D);
}

inline MaterialAnim *NewRows(int m)
{
    MaterialAnim *rotation = 0;
    int n = m;
    char *A = (char *)New(n * 0xC + g_ArrayHeaderSize);
    if (A)
        rotation = (MaterialAnim *)func_0898854C(A + g_ArrayHeaderSize, n, 0xC, MaterialAnim_Ctor, 0);
    return rotation;
}

struct LoadDir {
    int f0, n;
    int v[6];

    LoadDir() { AnimArcHeader_Ctor((int *)this); }

    ~LoadDir() { AnimArcHeader_Dtor(this, 2); }
};

extern void CharaAnimPaks_Load(CharaAnimPaks *charaAnimPaks, void *ar, unsigned char pooled)
{
    if (!ar)
        return;
    LoadDir d;
    if (!AnimArc_ReadHeader(ar, &d))
        return;
    if (d.n <= 0)
        return;
    if (pooled)
        charaAnimPaks->anims = (CharaAnim *)NewRows(d.n);
    else
        charaAnimPaks->anims = (CharaAnim *)(func_089884F8(
            d.n, 0xC, (void (*)(void *))MaterialAnim_Ctor, 0, (void *(*)(unsigned int))CharaAnimPaks_New, 0, 0));
    if (!charaAnimPaks->anims)
        return;
    charaAnimPaks->count = d.n;
    charaAnimPaks->file = ar;
    for (int i = 0; i < charaAnimPaks->count; i++) {
        void *e = AnimArc_GetEntryData((char *)ar, &d, i);
        MaterialAnim_SetData((MaterialAnim *)&charaAnimPaks->anims[i], (MaterialAnimData *)e);
        MaterialAnim_SetFlag((MaterialAnim *)&charaAnimPaks->anims[i], (unsigned int)g_MaterialAnimEnabled);
    }
}
