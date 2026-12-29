#ifndef GAME_SG_DIR_FUNCS_H
#define GAME_SG_DIR_FUNCS_H

#include "game/bool.h"
#include "game/screen_state.h"

typedef struct SgDir SgDir;

#ifdef __cplusplus
extern "C" {
#endif
void SgDir_CallState(const SgDir *sgDir, SgDir *sgDir2);
void SgDir_Close(void);
SgDir *SgDir_Ctor(SgDir *menu, int selection);
void SgDir_Draw(SgDir *dir);
void SgDir_Dtor(SgDir *dir, int f);
void SgDir_Finish(SgDir *dir);
int SgDir_IsDone(void);
void SgDir_LoadAssets(SgDir *dir);
void SgDir_SetPhase(ScreenState *screenState, int x);
void SgDir_StaticInit(void);
void SgDir_Unload(SgDir *dir);
void SgDir_Update(SgDir *dir);
void SgDir_UpdateClose(SgDir *dir);
void SgDir_UpdateMain(void);
void SgDir_UpdateOpen(SgDir *menu);
#ifdef __cplusplus
bool SgDir_IsState(ScreenState *state, ScreenStateFunc method);
bool SgDir_Open(int selection);
void SgDir_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void SgDir_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool SgDir_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
