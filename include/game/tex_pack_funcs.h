#ifndef GAME_TEX_PACK_FUNCS_H
#define GAME_TEX_PACK_FUNCS_H

struct ActorTextures;

extern "C" {
void *TexPack_Load(const char *name, ActorTextures *actorTextures, unsigned char tmp);
}

#endif
