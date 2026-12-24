#include "game/funcs.h"
#include "game/mob_layout.h"
typedef struct E { char pad[0x60]; void *f60; char pad2[0x20]; int f84; char pad3[0x58]; } E;

extern void *memset(void *, int, unsigned int);
int Mob_CreateVars(MobLayout *o)
{
    int i;
    if (o->vars) return 1;
    o->vars = Mem_NewArray(((E *)o->owner)->f84 * 4);
    if (o->vars == 0) return 0;
    memset(o->vars, 0, ((E *)o->owner)->f84 * 4);
    ((E *)o->owner)->f60 = o->vars;
    for (i = 1; i < o->speed; i++) {
        ((E *)o->owner)[i].f60 = ((E *)o->owner)[0].f60;
    }
    return 1;
}
