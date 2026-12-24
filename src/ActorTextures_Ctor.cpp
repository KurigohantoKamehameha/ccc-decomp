#include "game/actor.h"

extern "C" {
void TexBankEntry_Reset(ActorTextures *);

ActorTextures *ActorTextures_Ctor(ActorTextures *textures)
{
    textures->current = -1;
    textures->part1 = -1;
    textures->part2 = -1;
    textures->mode = 0;
    TexBankEntry_Reset(textures);
    return textures;
}
}
