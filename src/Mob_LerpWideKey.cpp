#include "game/mob.h"
#include "game/mob_funcs.h"

void Mob_LerpWideKey(Mob *self, MobKey *mobKey, const MobKey *mobKey2, const MobKey *mobKey22, float dur, float t)
{
    float D = dur * (1.0f / 256);
    float T = t * (1.0f / 256);
    mobKey->x = mobKey2->x + (mobKey22->x - mobKey2->x) / D * T;
    mobKey->y = mobKey2->y + (mobKey22->y - mobKey2->y) / D * T;
    mobKey->scaleX = mobKey2->scaleX + (mobKey22->scaleX - mobKey2->scaleX) / D * T;
    mobKey->scaleY = mobKey2->scaleY + (mobKey22->scaleY - mobKey2->scaleY) / D * T;
    mobKey->rotZ = mobKey2->rotZ + (mobKey22->rotZ - mobKey2->rotZ) / D * T;
    mobKey->color.word = -1;
    mobKey->color2 = 0;
}
