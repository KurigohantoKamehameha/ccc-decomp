#ifndef GAME_DAY_END_STATE_FUNCS_H
#define GAME_DAY_END_STATE_FUNCS_H

typedef struct ScreenState ScreenState;

#ifdef __cplusplus
extern "C" {
#endif
ScreenState *DayEndState_Ctor(ScreenState *screenState);
void DayEndState_Dtor(void *p, int flag);
#ifdef __cplusplus
}
#endif

#endif
