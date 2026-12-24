#ifndef GAME_POEM_TASK_STATE_FUNCS_H
#define GAME_POEM_TASK_STATE_FUNCS_H

typedef struct ScreenState ScreenState;

#ifdef __cplusplus
extern "C" {
#endif
ScreenState *PoemTaskState_Ctor(ScreenState *screenState);
void PoemTaskState_Dtor(void *p, int flag);
#ifdef __cplusplus
}
#endif

#endif
