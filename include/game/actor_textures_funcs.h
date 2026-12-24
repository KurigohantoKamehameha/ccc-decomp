#ifndef GAME_ACTOR_TEXTURES_FUNCS_H
#define GAME_ACTOR_TEXTURES_FUNCS_H

struct ActorTextures;

extern "C" {
ActorTextures *ActorTextures_Ctor(ActorTextures *textures);
int ActorTextures_Load(ActorTextures *textures, const char *path);
void ActorTextures_Release(ActorTextures *textures);
}

#endif
