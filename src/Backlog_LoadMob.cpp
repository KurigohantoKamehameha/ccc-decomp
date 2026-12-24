#include "game/mob_layout.h"
#include "game/backlog.h"
#include "game/mob.h"

extern "C" {
struct F {
    int flags;
    int frame;
};

struct MobLayout *LayoutRes_Get(int, int);
void Mob_SetPriority(struct MobLayout *, int);
struct Mob *Mob_CreateOrFail(int, struct MobLayout *, int, int, void *);

void Backlog_LoadMob(struct Backlog *o)
{
    struct MobLayout *l = LayoutRes_Get(0x25, 1);
    struct Mob *x;
    struct F *f;
    Mob_SetPriority(l, 0xD);
    x = Mob_CreateOrFail(1, l, -1, 0, 0);
    o->mob = x;
    *x->packs = 0x10;
    f = (struct F *)(((char *)l->parts) + 0x5A0);
    f->flags |= 0x400;
    f->frame = -1;
}
}
