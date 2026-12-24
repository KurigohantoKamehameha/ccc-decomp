#ifndef GAME_DAY_END_FUNCS_H
#define GAME_DAY_END_FUNCS_H

typedef struct DayEnd DayEnd;
typedef struct MethodPtr MethodPtr;
typedef struct ScreenStateRef ScreenStateRef;

#ifdef __cplusplus
extern "C" {
#endif
void DayEnd_CallState(const void *f, DayEnd *dayEnd);
int DayEnd_Ctor(DayEnd *dayEnd);
void DayEnd_Detach(void);
void DayEnd_Draw(DayEnd *dayEnd);
void DayEnd_Dtor(DayEnd *dayEnd, int f);
void DayEnd_InitGlobal(void);
int DayEnd_IsDone(void);
void DayEnd_LoadAssets(int param_1);
void DayEnd_OpenedStub(void);
void DayEnd_SetDone(DayEnd *dayEnd);
void DayEnd_SetPhase(DayEnd *dayEnd, int x);
void DayEnd_StartOpen(DayEnd *dayEnd);
int DayEnd_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
int DayEnd_Unload(int p0);
void DayEnd_Update(DayEnd *dayEnd);
void DayEnd_UpdateOpen(DayEnd *dayEnd);
#ifdef __cplusplus
bool DayEnd_IsState(void *s, MethodPtr v);
bool DayEnd_Open(void);
void DayEnd_SetState(void *s, MethodPtr v, bool b);
void DayEnd_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
