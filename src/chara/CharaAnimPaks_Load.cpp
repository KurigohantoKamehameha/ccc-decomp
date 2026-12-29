#include "game/chara_anim_paks.h"
#include "game/material_anim.h"
#include "game/array_funcs.h"
#include "game/anim_arc_funcs.h"
#include "game/anim_arc_header_funcs.h"
#include "game/chara_anim_paks_funcs.h"
#include "game/heap_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/chara_anim_paks_globals.h"
#include "game/mem_globals.h"

extern "C" MaterialAnim *func_089884F8(int, int, void (*)(void *), int, void *(*)(unsigned int), int, int);

inline void *New(unsigned int z)
{
    return Heap_NewOrFail(Heap_Get(3), z, 0x25, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9D);
}

inline MaterialAnim *NewRows(int m)
{
    MaterialAnim *r = 0;
    int n = m;
    char *A = (char *)New(n * 0xC + g_ArrayHeaderSize);
    if (A)
        r = (MaterialAnim *)func_0898854C(A + g_ArrayHeaderSize, n, 0xC, MaterialAnim_Ctor, 0);
    return r;
}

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
        MaterialAnim_SetFlag((MaterialAnim *)&charaAnimPaks->anims[i], (unsigned int)D_089BE5A8);
    }
}
