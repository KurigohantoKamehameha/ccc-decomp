#ifndef GAME_PRIM_TASK_FUNCS_H
#define GAME_PRIM_TASK_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void PrimTask_Create(void);
void PrimTask_Draw(int a, int b, int c, int d);
void PrimTask_Dtor(int param_1, unsigned int param_2);
void PrimTask_Update(void);
#ifdef __cplusplus
}
#endif

#endif
