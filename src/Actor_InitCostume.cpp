#include "game/funcs.h"
#include "game/actor.h"
inline void *operator new(unsigned n) { return Mem_New(n); }

struct Pack;
extern "C" void CostumePalettes_Ctor(Pack *);
struct Pack {
    char data[0xC0];
    Pack() { CostumePalettes_Ctor(this); }
};



extern "C" void Actor_SetCostumeTextures(Actor *, int, int);
extern "C" void Actor_SetCostumeTextures3(Actor *, int, int, int);
extern "C" void Actor_SetColorIds(Actor *, int, int);
extern "C" void Actor_SetAccessoryFlags(Actor *, int, int);
extern "C" void Actor_ApplyGlassColor(int, Actor *);
extern "C" void Actor_ApplyLegColor(int, Actor *);
extern "C" void Chara_SetDeathTextures(void *, int);

extern "C" void Actor_InitCostume(Actor *actor, int mode, int a, int b, int extra,
                              int first, int second, int accessoryFlags, int y)
{
    switch (mode) {
    case 0:
        actor->costumePack = new Pack;
        Actor_SetCostumeTextures(actor, a, b);
        Actor_SetColorIds(actor, first, second);
        Actor_SetAccessoryFlags(actor, accessoryFlags, y);
        Actor_ApplyGlassColor(first, actor);
        Actor_ApplyLegColor(second, actor);
        break;
    case 1:
        actor->costumePack = new Pack;
        Actor_SetCostumeTextures3(actor, a, b, extra);
        Actor_SetColorIds(actor, first, second);
        Actor_SetAccessoryFlags(actor, accessoryFlags, y);
        Actor_ApplyGlassColor(first, actor);
        Actor_ApplyLegColor(second, actor);
        break;
    }
    if (actor->modelVariant >= 2 && actor->modelVariant < 4)
        Chara_SetDeathTextures(actor->textures, 0);
}
