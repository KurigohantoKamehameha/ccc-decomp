#ifndef GAME_PROGRESS_FUNCS_H
#define GAME_PROGRESS_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct Progress Progress;
typedef struct ProgressParams ProgressParams;

#ifdef __cplusplus
extern "C" {
#endif
void Progress_CallState(const Progress *state, Progress *owner);
void Progress_Close(void);
Addr Progress_Ctor(Progress *progress, unsigned int kind);
void Progress_Draw(Progress *progress);
void Progress_Dtor(Progress *progress, int flags);
void Progress_Finish(Progress *progress);
int Progress_GetInMotion(Progress *progress);
unsigned int Progress_GetNextMotion(Progress *progress);
int Progress_IsDone(void);
void Progress_LoadAssets(Progress *progress);
void Progress_LoadPack(Progress *progress);
void Progress_ReleasePack(Progress *progress);
void Progress_SetParam(void *stateArg, const ProgressParams *progressParams);
void Progress_SetPhase(ScreenState *screenState, int phase);
void Progress_StaticInit(void);
void Progress_Unload(Progress *progress);
void Progress_Update(Progress *progress);
void Progress_UpdateMain(Progress *progress);
#ifdef __cplusplus
bool Progress_IsState(ScreenState *state, ScreenStateFunc method);
bool Progress_Open(int kind);
void Progress_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void Progress_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool Progress_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
