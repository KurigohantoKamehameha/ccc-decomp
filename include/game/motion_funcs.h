#ifndef GAME_MOTION_FUNCS_H
#define GAME_MOTION_FUNCS_H

typedef struct Motion Motion;

#ifdef __cplusplus
extern "C" {
#endif
Motion *Motion_Ctor(Motion *s);
void Motion_Dtor(void *r, int flag);
int Motion_FindPart(Motion *motion, int id);
float Motion_GetLength(Motion *r);
void Motion_LoadFile(Motion *r, char *src);
void Motion_LoadFileMode4(Motion *r, char *src);
void Motion_Release(Motion *r);
void Motion_Relocate(Motion *o);
#ifdef __cplusplus
}
#endif

#endif
