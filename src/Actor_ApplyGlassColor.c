#include "game/actor.h"
#include "game/costume.h"

extern const ColorPair g_GlassColors[1];
extern int CostumeColor_GetRgb(int, float *, float *, float *);
extern void Actor_SetGlassColor(Actor *, int, int);
extern int Actor_GetLegColorId(Actor *);
extern void Actor_SetColorIds(Actor *, int, int);
int Actor_ApplyGlassColor(int id, Actor *actor)
{
    float r, g, b;
    const ColorPair *pair;
    if (!actor || !actor->costumePack)
        return 0;
    r = 255.0f;
    g = 255.0f;
    b = 255.0f;
    if (!CostumeColor_GetRgb(id, &r, &g, &b))
        return 0;
    int index = id - 1;
    pair = (const ColorPair *)((unsigned int)(index * 8) + (unsigned int)g_GlassColors);
    Actor_SetGlassColor(actor, pair->from, pair->to);
    Actor_SetColorIds(actor, id, Actor_GetLegColorId(actor));
    return 1;
}
