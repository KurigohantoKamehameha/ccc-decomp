#ifndef GAME_SG_DIR_STATE_FUNCS_H
#define GAME_SG_DIR_STATE_FUNCS_H

struct ScreenState;

extern "C" {
ScreenState *SgDirState_Ctor(ScreenState *screenState);
void SgDirState_Dtor(void *p, int flag);
}

#endif
