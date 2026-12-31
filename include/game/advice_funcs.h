#ifndef GAME_ADVICE_FUNCS_H
#define GAME_ADVICE_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct Advice Advice;
typedef struct AdviceParams AdviceParams;

#ifdef __cplusplus
extern "C" {
#endif
void Advice_CallState(const Advice *state, Advice *owner);
void Advice_Close(void);
Addr Advice_Ctor(Advice *advice);
void Advice_Draw(Advice *advice);
void Advice_Dtor(Advice *advice, int flags);
void Advice_Finish(Advice *advice);
int Advice_IsDone(void);
void Advice_LoadAssets(Advice *advice);
void Advice_LoadPack(Advice *advice);
void Advice_ReleasePack(Advice *advice);
void Advice_SetParam(void *stateArg, const AdviceParams *adviceParams);
void Advice_SetPhase(ScreenState *screenState, int phase);
void Advice_StaticInit(void);
void Advice_Unload(Advice *advice);
void Advice_Update(Advice *advice);
void Advice_UpdateMotion(Advice *menu);
#ifdef __cplusplus
bool Advice_IsState(ScreenState *state, ScreenStateFunc method);
bool Advice_Open(void);
void Advice_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void Advice_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool Advice_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
