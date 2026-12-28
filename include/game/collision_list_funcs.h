#ifndef GAME_COLLISION_LIST_FUNCS_H
#define GAME_COLLISION_LIST_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int CollisionList_Add(int data, int unused, int matrix);
void CollisionList_Clear(void);
void CollisionList_Init(void);
#ifdef __cplusplus
}
#endif

#endif
