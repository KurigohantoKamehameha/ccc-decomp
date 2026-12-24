#include "game/actor.h"

typedef struct { int first, second; } Pair;
extern const Pair g_GlassColors[1];
extern int CostumeColor_GetRgb(int, float *, float *, float *);
extern void Actor_SetGlassColor(Actor *, int, int);
extern int Actor_GetLegColorId(Actor *);
extern void Actor_SetColorIds(Actor *, int, int);
int Actor_ApplyGlassColor(int id, Actor *actor)
{
    float x, y, z;
    const Pair *pair;
    if (!actor || !actor->costumePack)
        return 0;
    x = 255.0f; y = 255.0f; z = 255.0f;
    if (!CostumeColor_GetRgb(id, &x, &y, &z))
        return 0;
    int index = id - 1; pair = (const Pair *)((unsigned int)(index * 8) + (unsigned int)g_GlassColors);
    Actor_SetGlassColor(actor, pair->first, pair->second);
    Actor_SetColorIds(actor, id, Actor_GetLegColorId(actor));
    return 1;
}
