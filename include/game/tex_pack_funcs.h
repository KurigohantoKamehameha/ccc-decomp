#ifndef GAME_TEX_PACK_FUNCS_H
#define GAME_TEX_PACK_FUNCS_H

typedef struct ActorTextures ActorTextures;

#ifdef __cplusplus
extern "C" {
#endif
void *TexPack_Load(const char *name, ActorTextures *actorTextures, unsigned char pooled);
#ifdef __cplusplus
}
#endif

#endif
