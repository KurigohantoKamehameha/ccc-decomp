#ifndef GAME_TRAIL_TASK_FUNCS_H
#define GAME_TRAIL_TASK_FUNCS_H

struct Vec3WA;

extern "C" {
void *TrailTask_Ctor(void *o, Vec3WA *src, int c, int d, float f);
void TrailTask_Draw(int arg0);
void TrailTask_Dtor(void *t, int f);
void TrailTask_Update(void *oArg);
}

#endif
