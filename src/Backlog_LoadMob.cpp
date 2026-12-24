#include "game/mob_layout.h"
#include "game/backlog.h"
#include "game/mob.h"
#include "game/backlog_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
struct F {
    int flags;
    int frame;
};

void Backlog_LoadMob(Backlog *o)
{
    struct MobLayout *l = (MobLayout *)LayoutRes_Get(0x25, 1);
    struct Mob *x;
    struct F *f;
    Mob_SetPriority((Script *)l, 0xD);
    x = Mob_CreateOrFail(1, (Script *)l, -1, 0, 0);
    o->mob = x;
    *x->packs = 0x10;
    f = (struct F *)(((char *)l->parts) + 0x5A0);
    f->flags |= 0x400;
    f->frame = -1;
}
}
