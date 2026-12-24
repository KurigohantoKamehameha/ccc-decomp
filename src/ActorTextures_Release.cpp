#include "game/actor.h"
#include "game/actor_textures_funcs.h"

extern "C" void TexBank_Destroy(ActorTextures *);

void ActorTextures_Release(ActorTextures *textures)
{
    if (textures->textures != 0) {
        TexBank_Destroy(textures);
    }
    textures->part2 = -1;
    textures->part1 = -1;
    textures->current = -1;
}
