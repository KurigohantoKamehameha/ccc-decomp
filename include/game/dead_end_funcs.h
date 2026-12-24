#ifndef GAME_DEAD_END_FUNCS_H
#define GAME_DEAD_END_FUNCS_H

#include "game/screen_state.h"

typedef struct DeadEnd DeadEnd;
typedef struct DeadEndParams DeadEndParams;
typedef struct Menu Menu;

#ifdef __cplusplus
extern "C" {
#endif
void DeadEnd_CallState(const void *f, DeadEnd *deadEnd);
void DeadEnd_Close(void);
unsigned int *DeadEnd_Ctor(DeadEnd *end, unsigned int param_2, unsigned int kind);
void DeadEnd_Draw(DeadEnd *end);
void DeadEnd_Dtor(DeadEnd *end, int f);
void DeadEnd_Finish(DeadEnd *end);
int DeadEnd_IsDone(void);
void DeadEnd_LoadAssets(Menu *menu);
void DeadEnd_LoadPack(DeadEnd *end);
int DeadEnd_Open(int arg0, int kind);
void DeadEnd_ReleasePack(DeadEnd *end);
void DeadEnd_SetParam(void *state, const DeadEndParams *deadEndParams);
void DeadEnd_SetPhase(ScreenState *screenState, int x);
void DeadEnd_StartClose(DeadEnd *end);
void DeadEnd_StaticInit(void);
void DeadEnd_Unload(DeadEnd *end);
void DeadEnd_Update(DeadEnd *end);
void DeadEnd_UpdateEventUi(DeadEnd *end);
void DeadEnd_UpdateImage(DeadEnd *end);
void DeadEnd_UpdateMain(DeadEnd *end);
#ifdef __cplusplus
bool DeadEnd_IsState(ScreenState *state, ScreenStateFunc method);
void DeadEnd_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void DeadEnd_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool DeadEnd_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
