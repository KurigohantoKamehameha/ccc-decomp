#include "game/actor.h"
#include "game/actor_textures_funcs.h"
#include "game/tex_pack_funcs.h"

extern "C" {
int ActorTextures_Load(ActorTextures *textures, const char *path)
{
    if (!path)
        return 0;
    ActorTextures_Release(textures);
    TexPack_Load(path, textures, 0);
    return 1;
}
}
