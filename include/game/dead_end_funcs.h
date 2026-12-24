#ifndef GAME_DEAD_END_FUNCS_H
#define GAME_DEAD_END_FUNCS_H

struct DeadEnd;
struct DeadEndParams;
struct Menu;
struct MethodPtr;
struct ScreenState;
struct ScreenStateRef;

extern "C" {
void DeadEnd_CallState(const void *f, DeadEnd *deadEnd);
void DeadEnd_Close(void);
void DeadEnd_Draw(DeadEnd *end);
void DeadEnd_Dtor(DeadEnd *end, int f);
void DeadEnd_Finish(DeadEnd *end);
int DeadEnd_IsDone(void);
void DeadEnd_LoadAssets(Menu *menu);
int DeadEnd_LoadPack(DeadEnd *end);
int DeadEnd_Open(int arg0, int kind);
int DeadEnd_ReleasePack(DeadEnd *end);
void DeadEnd_SetParam(void *state, const DeadEndParams *deadEndParams);
void DeadEnd_SetPhase(ScreenState *screenState, int x);
void DeadEnd_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
void DeadEnd_StartClose(DeadEnd *end);
int DeadEnd_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
int DeadEnd_StaticInit(void);
int DeadEnd_Unload(DeadEnd *end);
void DeadEnd_Update(DeadEnd *end);
void DeadEnd_UpdateEventUi(DeadEnd *end);
void DeadEnd_UpdateImage(DeadEnd *end);
void DeadEnd_UpdateMain(DeadEnd *end);
}

#endif
