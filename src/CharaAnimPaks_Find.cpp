#include "game/chara_anim_paks.h"
#include "game/anim_arc_entry_funcs.h"
#include "game/anim_arc_funcs.h"
#include "game/anim_arc_header_funcs.h"
#include "game/chara_anim_paks_funcs.h"
#include "game/libc_funcs.h"
#include "game/str_funcs.h"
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

extern "C" {
extern const char s_fmt_04d[1];
}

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

extern "C" MaterialAnim *CharaAnimPaks_Find(CharaAnimPaks *paks, int id)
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
