#include "game/mob.h"

extern "C" void Mob_LerpWideKey(void *self, MobKey *o, const MobKey *a, const MobKey *b, float dur, float t)
{
    float D = dur * (1.0f / 256);
    float T = t * (1.0f / 256);
    o->x = a->x + (b->x - a->x) / D * T;
    o->y = a->y + (b->y - a->y) / D * T;
    o->scaleX = a->scaleX + (b->scaleX - a->scaleX) / D * T;
    o->scaleY = a->scaleY + (b->scaleY - a->scaleY) / D * T;
    o->rotZ = a->rotZ + (b->rotZ - a->rotZ) / D * T;
    o->color.word = -1;
    o->color2 = 0;
}
