#include "game/actor_funcs.h"
#include "game/chara_funcs.h"
#include "game/costume_palettes_funcs.h"
#include "game/mem_funcs.h"

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct CostumePalettes {
    char palettes[3][0x40];

    CostumePalettes() { CostumePalettes_Ctor((int)this); }
};

void Actor_InitCostume(Actor *actor, int mode, int ankle, int second, int pants, int glassColor, int legColor,
    int accessory, int accessoryArg)
{
    switch (mode) {
    case 0:
        actor->costumePack = new CostumePalettes;
        Actor_SetCostumeTextures(actor, ankle, second);
        Actor_SetColorIds(actor, glassColor, legColor);
        Actor_SetAccessoryFlags(actor, accessory, accessoryArg);
        Actor_ApplyGlassColor(glassColor, actor);
        Actor_ApplyLegColor(legColor, actor);
        break;
    case 1:
        actor->costumePack = new CostumePalettes;
        Actor_SetCostumeTextures3(actor, ankle, second, pants);
        Actor_SetColorIds(actor, glassColor, legColor);
        Actor_SetAccessoryFlags(actor, accessory, accessoryArg);
        Actor_ApplyGlassColor(glassColor, actor);
        Actor_ApplyLegColor(legColor, actor);
        break;
    }
    if (actor->modelVariant >= 2 && actor->modelVariant < 4)
        Chara_SetDeathTextures(actor->textures, 0);
}
