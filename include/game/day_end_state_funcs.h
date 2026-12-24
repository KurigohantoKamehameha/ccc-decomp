#ifndef GAME_DAY_END_STATE_FUNCS_H
#define GAME_DAY_END_STATE_FUNCS_H

struct ScreenState;

extern "C" {
ScreenState *DayEndState_Ctor(ScreenState *screenState);
void DayEndState_Dtor(void *p, int flag);
}

#endif
