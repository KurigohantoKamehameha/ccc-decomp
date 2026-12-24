#include "game/actor.h"

extern "C" {
void ActorTextures_Release(ActorTextures *);
int TexPack_Load(const char *, ActorTextures *, int);

int ActorTextures_Load(ActorTextures *textures, const char *path)
{
    if (!path)
        return 0;
    ActorTextures_Release(textures);
    TexPack_Load(path, textures, 0);
    return 1;
}
}
