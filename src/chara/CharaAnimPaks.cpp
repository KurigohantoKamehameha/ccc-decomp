#include "game/chara_anim_paks.h"
#include "game/anim_arc_entry_funcs.h"
#include "game/anim_arc_funcs.h"
#include "game/anim_arc_header_funcs.h"
#include "game/chara_anim_paks_funcs.h"
#include "game/chara_anim_paks_globals.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/str_funcs.h"

extern "C" {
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

struct Row {
    int a, b, c;
};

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
                return (MaterialAnim *)(&((Row *)paks->anims)[i]);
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
