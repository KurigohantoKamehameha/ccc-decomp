#ifndef GAME_COLLISION_LIST_FUNCS_H
#define GAME_COLLISION_LIST_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
Addr CollisionList_Add(Addr data, int unused, Addr matrix);
void CollisionList_Clear(void);
void CollisionList_Init(void);
#ifdef __cplusplus
}
#endif

#endif
