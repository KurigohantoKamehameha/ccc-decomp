#ifndef GAME_INFO_MAT_POP_STATE_FUNCS_H
#define GAME_INFO_MAT_POP_STATE_FUNCS_H

struct ScreenState;

extern "C" {
ScreenState *InfoMatPopState_Ctor(ScreenState *screenState);
void InfoMatPopState_Dtor(void *p, int flag);
}

#endif
