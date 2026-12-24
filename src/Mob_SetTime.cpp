#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

struct B {
    int a, b, length;
};

struct A {
    int a;
    B *item;
};

static inline int Min(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

void Mob_SetTime(Mob *o, int v)
{
    if (v == -1) {
        if (((A *)o->anim))
            o->time = (((A *)o->anim)->item->length + o->extraFrames) << 8;
    } else {
        o->time = v << 8;
        o->time = Min((((A *)o->anim)->item->length + o->extraFrames) << 8, o->time);
    }
}
