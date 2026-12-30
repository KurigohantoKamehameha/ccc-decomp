#ifndef GAME_SVT_SELECT_FUNCS_H
#define GAME_SVT_SELECT_FUNCS_H

#include "game/bool.h"
#include "game/screen_state.h"

typedef struct SvtSelect SvtSelect;
typedef struct SvtSelectParams SvtSelectParams;

#ifdef __cplusplus
extern "C" {
#endif
void SvtSelect_CallState(const SvtSelect *svtSelect, SvtSelect *svtSelect2);
void SvtSelect_Close(void);
SvtSelect *SvtSelect_Ctor(SvtSelect *select);
void SvtSelect_Draw(SvtSelect *dialog);
void SvtSelect_Dtor(SvtSelect *select, unsigned int flags);
void SvtSelect_Finish(SvtSelect *select);
int SvtSelect_IsDone(void);
void SvtSelect_LoadAssets(SvtSelect *menu);
void SvtSelect_SetParam(void *state, const SvtSelectParams *svtSelectParams);
void SvtSelect_SetPhase(ScreenState *screenState, int x);
void SvtSelect_StaticInit(void);
void SvtSelect_Unload(SvtSelect *svtSelect);
void SvtSelect_Update(SvtSelect *select);
void SvtSelect_UpdateClose(SvtSelect *svtSelect);
void SvtSelect_UpdateMain(SvtSelect *svtSelect);
void SvtSelect_UpdateOpen(SvtSelect *svtSelect);
#ifdef __cplusplus
bool SvtSelect_IsState(ScreenState *state, ScreenStateFunc method);
bool SvtSelect_Open(void);
void SvtSelect_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void SvtSelect_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool SvtSelect_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
