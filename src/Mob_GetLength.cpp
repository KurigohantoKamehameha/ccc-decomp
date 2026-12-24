#include "game/mob.h"
#include "game/mob_funcs.h"

struct B {
    int a, b, length;
};

struct A {
    int a;
    B *item;
};

int Mob_GetLength(Mob *m)
{
    if (((A *)m->anim))
        return ((A *)m->anim)->item->length + m->extraFrames;
    return 0;
}
