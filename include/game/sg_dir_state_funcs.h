#ifndef GAME_SG_DIR_STATE_FUNCS_H
#define GAME_SG_DIR_STATE_FUNCS_H

typedef struct ScreenState ScreenState;

#ifdef __cplusplus
extern "C" {
#endif
ScreenState *SgDirState_Ctor(ScreenState *screenState);
void SgDirState_Dtor(void *p, int flag);
#ifdef __cplusplus
}
#endif

#endif
