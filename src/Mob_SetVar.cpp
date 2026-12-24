#include "game/mob_layout.h"

extern "C" void Mob_SetVar(MobLayout *t, int i, int v)
{
    if (((int *)t->vars))
        ((int *)t->vars)[i] = v;
}
