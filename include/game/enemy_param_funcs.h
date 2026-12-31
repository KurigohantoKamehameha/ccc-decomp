#ifndef GAME_ENEMY_PARAM_FUNCS_H
#define GAME_ENEMY_PARAM_FUNCS_H

#include "game/addr.h"

typedef struct EnemyParam EnemyParam;

#ifdef __cplusplus
extern "C" {
#endif
int EnemyParam_Copy(EnemyParam *enemyParam, Addr arg1, int arg2);
#ifdef __cplusplus
}
#endif

#endif
