#ifndef GAME_COLLISION_LIST_FUNCS_H
#define GAME_COLLISION_LIST_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int CollisionList_Add(int p0, int p1, int p2);
void CollisionList_Clear(void);
void CollisionList_Init(void);
#ifdef __cplusplus
}
#endif

#endif
