#ifndef GAME_MOTION_FUNCS_H
#define GAME_MOTION_FUNCS_H

typedef struct Motion Motion;

#ifdef __cplusplus
extern "C" {
#endif
Motion *Motion_Ctor(Motion *motion);
void Motion_Dtor(void *motion, int flag);
int Motion_FindPart(Motion *motion, int id);
float Motion_GetLength(Motion *motion);
void Motion_LoadFile(Motion *motion, char *src);
void Motion_LoadAtHeapEnd(Motion *motion, char *src);
void Motion_Release(Motion *motion);
void Motion_Relocate(Motion *motion);
#ifdef __cplusplus
}
#endif

#endif
