#ifndef GAME_MINIMAP_FLAGS_FUNCS_H
#define GAME_MINIMAP_FLAGS_FUNCS_H

#include "game/bool.h"

typedef struct EnemyFlag EnemyFlag;

#ifdef __cplusplus
extern "C" {
#endif
void MinimapFlags_Add(EnemyFlag *enemyFlag, int v, unsigned char b);
void MinimapFlags_Clear(EnemyFlag *enemyFlag);
void *MinimapFlags_Ctor(void *p);
void MinimapFlags_Dtor(void *p, int flag);
void MinimapFlags_Remove(EnemyFlag *enemyFlag, int v);
#ifdef __cplusplus
bool MinimapFlags_Get(EnemyFlag *enemyFlag, int id, unsigned char *out);
}
#endif

#endif
