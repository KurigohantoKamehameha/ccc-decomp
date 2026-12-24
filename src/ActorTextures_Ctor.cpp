#include "game/actor.h"
#include "game/actor_textures_funcs.h"
#include "game/tex_bank_entry_funcs.h"

extern "C" {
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
