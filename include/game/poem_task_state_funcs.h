#ifndef GAME_POEM_TASK_STATE_FUNCS_H
#define GAME_POEM_TASK_STATE_FUNCS_H

struct ScreenState;

extern "C" {
ScreenState *PoemTaskState_Ctor(ScreenState *screenState);
void PoemTaskState_Dtor(void *p, int flag);
}

#endif
