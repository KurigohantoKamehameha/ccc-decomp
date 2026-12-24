#ifndef GAME_TRAIL_TASK_FUNCS_H
#define GAME_TRAIL_TASK_FUNCS_H

typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void *TrailTask_Ctor(void *o, Vec3WA *src, int c, int d, float f);
void TrailTask_Draw(int arg0);
void TrailTask_Dtor(void *t, int f);
void TrailTask_Update(void *oArg);
#ifdef __cplusplus
}
#endif

#endif
