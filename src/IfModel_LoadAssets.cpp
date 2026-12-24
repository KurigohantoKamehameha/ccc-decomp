#include "game/vec.h"
#include "game/if_model.h"
#include "game/if_model_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/if_model_globals.h"

extern "C" {
typedef struct MobHead {
    unsigned int flags;
    char p[0x18];
    int *f1C;
} MobHead;

extern const char s_interface_ifmodel_s_txb[1], s_interface_ifmodel_s_dat[1], s_interface_ifmodel_s_mob[1];

static __inline int G58(IfModel **p)
{
    return (*p)->priority;
}

static __inline void SetK(MobHead *m, int k)
{
    *m->f1C = k;
}

static __inline void SetZyx(Vec4 *p, float z, float y, float x)
{
    p->x = x;
    p->y = y;
    p->z = z;
}

static __inline void Set(Vec4 *p, float x, float y, float z)
{
    p->x = x;
    p->y = y;
    p->z = z;
}

static __inline void SetPos(void *l, Vec4 *p)
{
    Mob_MoveRootParts((Script *)l, (const Vec3A *)p);
}

void IfModel_LoadAssets(IfModel *model)
{
    char path[0x100];
    float f = 136.0f;
    Vec4 pos;
    float z = 0;
    IfModel *t = model;
    IfModel **pt = &t;
    pos.x = 240.0f;
    int kindValue = model->modelId;
    pos.y = f;
    pos.z = z;
    sprintf(path, s_interface_ifmodel_s_txb, g_IfModelNames[kindValue]);
    TexBank_Load(path, 0x10C, 0);
    sprintf(path, s_interface_ifmodel_s_dat, t->modelId[g_IfModelNames]);
    LayoutRes_Load(path, 0x44, (void *)1);
    sprintf(path, s_interface_ifmodel_s_mob, t->modelId[g_IfModelNames]);
    ResTable_Add(path, 0x1C);
    Vec4 *q = &pos;
    Mob_MoveRootParts(LayoutRes_Get(0x44, 1), (const Vec3A *)q);
    Mob_SetFrame(LayoutRes_Get(0x44, 1), 0x10C);
    Mob_SetPriority(LayoutRes_Get(0x44, 1), t->priority);
    MobHead *m = (MobHead *)Mob_CreateOrFail(1, LayoutRes_Get(0x44, 1), -1, 0, 0);
    model = t;
    IfModel *sValue = model;
    model->mob = (int)m;
    *m->f1C = 0x1C;
    if (sValue->hidden != 0)
        ((MobHead *)model->mob)->flags |= 1;
    Mob_Play(((Mob *)model->mob), -1, 0, 0);
}
}
