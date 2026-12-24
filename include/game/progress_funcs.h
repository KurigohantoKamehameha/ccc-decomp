#ifndef GAME_PROGRESS_FUNCS_H
#define GAME_PROGRESS_FUNCS_H

struct MethodPtr;
struct Progress;
struct ProgressParams;
struct ScreenState;
struct ScreenStateRef;

extern "C" {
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
bool Progress_Open(int a);
int Progress_ReleasePack(Progress *progress);
void Progress_SetParam(void *stateArg, const ProgressParams *progressParams);
void Progress_SetPhase(ScreenState *screenState, int x);
void Progress_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
int Progress_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void Progress_StaticInit(void);
int Progress_Unload(Progress *progress);
void Progress_Update(Progress *progress);
void Progress_UpdateMain(Progress *menu);
}

#endif
