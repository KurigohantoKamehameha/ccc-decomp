#ifndef GAME_DAY_END_FUNCS_H
#define GAME_DAY_END_FUNCS_H

#include "game/bool.h"
#include "game/screen_state.h"

typedef struct DayEnd DayEnd;

#ifdef __cplusplus
extern "C" {
#endif
void DayEnd_CallState(const void *state, DayEnd *dayEnd);
DayEnd *DayEnd_Ctor(DayEnd *dayEnd);
void DayEnd_Detach(void);
void DayEnd_Draw(DayEnd *dayEnd);
void DayEnd_Dtor(DayEnd *dayEnd, int flags);
void DayEnd_InitGlobal(void);
int DayEnd_IsDone(void);
void DayEnd_LoadAssets(DayEnd *dayEnd);
void DayEnd_OpenedStub(void);
void DayEnd_SetDone(DayEnd *dayEnd);
void DayEnd_SetPhase(DayEnd *dayEnd, int phase);
void DayEnd_StartOpen(DayEnd *dayEnd);
void DayEnd_Unload(DayEnd *dayEnd);
void DayEnd_Update(DayEnd *dayEnd);
void DayEnd_UpdateOpen(DayEnd *dayEnd);
#ifdef __cplusplus
bool DayEnd_IsState(ScreenState *state, ScreenStateFunc method);
bool DayEnd_Open(void);
void DayEnd_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void DayEnd_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool DayEnd_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
