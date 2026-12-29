#include "game/anim_arc_funcs.h"
#include "game/anim_arc_header_funcs.h"
#include "game/chara_anim_paks_funcs.h"
#include "game/heap_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/chara_anim_paks_globals.h"
#include "game/mem_globals.h"

struct Arc {
    int a, b, c;
};

extern "C" Arc *func_0898854C(char *, int, int, void (*)(void *), int);
extern "C" Arc *func_089884F8(int, int, void (*)(void *), int, void *(*)(unsigned int), int, int);

inline void *New(unsigned int z)
{
    return Heap_NewOrFail(Heap_Get(3), z, 0x25, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9D);
}

inline Arc *NewRows(int m)
{
    Arc *r = 0;
    int n = m;
    char *A = (char *)New(n * 0xC + g_ArrayHeaderSize);
    if (A)
        r = func_0898854C(A + g_ArrayHeaderSize, n, 0xC, (void (*)(void *))MaterialAnim_Ctor, 0);
    return r;
}

struct CharaAnimPaks {
    void *ar;
    Arc *rows;
    int n;
};

struct Dir {
    int f0, n;
    int v[6];

    Dir() { AnimArcHeader_Ctor((int *)this); }

    ~Dir() { AnimArcHeader_Dtor(this, 2); }
};

extern "C" void CharaAnimPaks_Load(CharaAnimPaks *charaAnimPaks, void *ar, unsigned char pooled)
{
    if (!ar)
        return;
    Dir d;
    if (!AnimArc_ReadHeader(ar, &d))
        return;
    if (d.n <= 0)
        return;
    if (pooled)
        charaAnimPaks->rows = NewRows(d.n);
    else
        charaAnimPaks->rows = func_089884F8(
            d.n, 0xC, (void (*)(void *))MaterialAnim_Ctor, 0, (void *(*)(unsigned int))CharaAnimPaks_New, 0, 0);
    if (!charaAnimPaks->rows)
        return;
    charaAnimPaks->n = d.n;
    charaAnimPaks->ar = ar;
    for (int i = 0; i < charaAnimPaks->n; i++) {
        void *e = AnimArc_GetEntryData((char *)ar, &d, i);
        MaterialAnim_SetData((MaterialAnim *)&charaAnimPaks->rows[i], (MaterialAnimData *)e);
        MaterialAnim_SetFlag((MaterialAnim *)&charaAnimPaks->rows[i], (unsigned int)D_089BE5A8);
    }
}
