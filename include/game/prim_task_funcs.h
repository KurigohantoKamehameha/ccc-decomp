#ifndef GAME_PRIM_TASK_FUNCS_H
#define GAME_PRIM_TASK_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void PrimTask_Create(void);
void PrimTask_Draw(int a, int b, int c, int d);
void PrimTask_Dtor(Addr task, unsigned int flag);
void PrimTask_Update(void);
#ifdef __cplusplus
}
#endif

#endif
