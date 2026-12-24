#include "game/if_model_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob_funcs.h"
#include "game/path_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
typedef struct X X;
typedef struct O O;

struct X {
    char p[0x1C];
    int *packs;
};

struct O {
    char p[0x48];
    struct X *mob;
    char q[4];
    int bank;
    int layoutId;
    int resId;
    char r[0x68 - 0x5C];
    int priority;
    char name[4];
};

extern char D_089BD6A0[1];
extern char D_089BD6BC[1];
extern char D_089BD6D8[1];

void IfModel_LoadAssets2(void *oArg)
{
    O *o = (O *)oArg;
    float *pos;
    char name[256];
    char path[256];
    float v[4];
    v[0] = 240.0f;
    v[1] = 136.0f;
    v[2] = 0.0f;
    pos = v;
    Path_StripExt(o->name, name);
    Path_GetFileName(name, name);
    sprintf(path, D_089BD6A0, name);
    TexBank_Load(path, o->bank, 0);
    memset(path, 0, 0xFF);
    sprintf(path, D_089BD6BC, name);
    LayoutRes_Load(path, o->layoutId, (void *)1);
    memset(path, 0, 0xFF);
    sprintf(path, D_089BD6D8, name);
    ResTable_Add(path, o->resId);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(o->layoutId, 1), (const Vec3A *)pos);
    Mob_SetFrame((Script *)(void *)LayoutRes_Get(o->layoutId, 1), o->bank);
    Mob_SetPriority((Script *)(void *)LayoutRes_Get(o->layoutId, 1), o->priority);
    o->mob = (X *)Mob_CreateOrFail(1, (Script *)(void *)LayoutRes_Get(o->layoutId, 1), -1, 0, 0);
    *o->mob->packs = 0x1C;
    if (o->mob) {
        *o->mob->packs = 0x1C;
    }
}
}
