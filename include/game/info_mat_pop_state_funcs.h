#ifndef GAME_INFO_MAT_POP_STATE_FUNCS_H
#define GAME_INFO_MAT_POP_STATE_FUNCS_H

typedef struct ScreenState ScreenState;

#ifdef __cplusplus
extern "C" {
#endif
ScreenState *InfoMatPopState_Ctor(ScreenState *screenState);
void InfoMatPopState_Dtor(void *p, int flag);
#ifdef __cplusplus
}
#endif

#endif
