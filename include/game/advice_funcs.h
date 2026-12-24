#ifndef GAME_ADVICE_FUNCS_H
#define GAME_ADVICE_FUNCS_H

struct Advice;
struct AdviceParams;
struct MethodPtr;
struct ScreenState;
struct ScreenStateRef;

extern "C" {
void Advice_CallState(const Advice *advice, Advice *advice2);
void Advice_Close(void);
void Advice_Draw(Advice *advice);
void Advice_Dtor(Advice *advice, int f);
int Advice_Finish(Advice *advice);
int Advice_IsDone(void);
void Advice_LoadAssets(Advice *advice);
int Advice_LoadPack(Advice *advice);
bool Advice_Open(void);
int Advice_ReleasePack(Advice *advice);
void Advice_SetParam(void *stateArg, const AdviceParams *adviceParams);
void Advice_SetPhase(ScreenState *screenState, int x);
void Advice_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
int Advice_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
int Advice_StaticInit(void);
void Advice_Unload(Advice *advice);
void Advice_Update(Advice *advice);
void Advice_UpdateMotion(Advice *menu);
}

#endif
