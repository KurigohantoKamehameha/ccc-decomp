#include "game/actor.h"
#include "game/actor_textures_funcs.h"
#include "game/tex_bank_entry_funcs.h"
#include "game/tex_pack_funcs.h"

extern "C" {
extern void TexBank_Destroy(ActorTextures *);
}

ActorTextures *ActorTextures_Ctor(ActorTextures *textures)
{
    textures->current = -1;
    textures->part1 = -1;
    textures->part2 = -1;
    textures->mode = 0;
    TexBankEntry_Reset(textures);
    return textures;
}

int ActorTextures_Load(ActorTextures *textures, const char *path)
{
    if (!path)
        return 0;
    ActorTextures_Release(textures);
    TexPack_Load(path, textures, 0);
    return 1;
}

void ActorTextures_Release(ActorTextures *textures)
{
    if (textures->textures != 0) {
        TexBank_Destroy(textures);
    }
    textures->part2 = -1;
    textures->part1 = -1;
    textures->current = -1;
}
