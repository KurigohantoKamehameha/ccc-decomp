#include "game/actor.h"

extern "C" void TexBank_Destroy(ActorTextures *);

extern "C" void ActorTextures_Release(ActorTextures *textures)
{
    if (textures->textures != 0) {
        TexBank_Destroy(textures);
    }
    textures->f18 = -1;
    textures->f14 = -1;
    textures->current = -1;
}
