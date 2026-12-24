#ifndef GAME_PROGRESS_FUNCS_H
#define GAME_PROGRESS_FUNCS_H

typedef struct MethodPtr MethodPtr;
typedef struct Progress Progress;
typedef struct ProgressParams ProgressParams;
typedef struct ScreenState ScreenState;
typedef struct ScreenStateRef ScreenStateRef;

#ifdef __cplusplus
extern "C" {
#endif
void Progress_CallState(const Progress *progress, Progress *progress2);
void Progress_Close(void);
void Progress_Draw(Progress *progress);
void Progress_Dtor(Progress *progress, int f);
int Progress_Finish(Progress *progress);
int Progress_GetInMotion(Progress *progress);
unsigned int Progress_GetNextMotion(Progress *progress);
int Progress_IsDone(void);
void Progress_LoadAssets(Progress *menu);
int Progress_LoadPack(Progress *progress);
int Progress_ReleasePack(Progress *progress);
void Progress_SetParam(void *stateArg, const ProgressParams *progressParams);
void Progress_SetPhase(ScreenState *screenState, int x);
int Progress_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void Progress_StaticInit(void);
int Progress_Unload(Progress *progress);
void Progress_Update(Progress *progress);
void Progress_UpdateMain(Progress *menu);
#ifdef __cplusplus
bool Progress_IsState(Progress *progress, MethodPtr v);
bool Progress_Open(int a);
void Progress_SetState(ScreenState *screenState, MethodPtr v, bool b);
void Progress_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
