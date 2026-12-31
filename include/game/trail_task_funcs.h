#ifndef GAME_TRAIL_TASK_FUNCS_H
#define GAME_TRAIL_TASK_FUNCS_H

#include "game/addr.h"

typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void *TrailTask_Ctor(void *task, Vec3WA *target, int color, int edgeColor, float width);
void TrailTask_Draw(Addr task);
void TrailTask_Dtor(void *task, int flags);
void TrailTask_Update(void *task);
#ifdef __cplusplus
}
#endif

#endif
