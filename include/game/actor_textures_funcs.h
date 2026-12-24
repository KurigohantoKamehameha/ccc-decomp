#ifndef GAME_ACTOR_TEXTURES_FUNCS_H
#define GAME_ACTOR_TEXTURES_FUNCS_H

typedef struct ActorTextures ActorTextures;

#ifdef __cplusplus
extern "C" {
#endif
ActorTextures *ActorTextures_Ctor(ActorTextures *textures);
int ActorTextures_Load(ActorTextures *textures, const char *path);
void ActorTextures_Release(ActorTextures *textures);
#ifdef __cplusplus
}
#endif

#endif
