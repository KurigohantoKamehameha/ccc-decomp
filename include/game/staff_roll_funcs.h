#ifndef GAME_STAFF_ROLL_FUNCS_H
#define GAME_STAFF_ROLL_FUNCS_H

typedef struct MethodPtr MethodPtr;
typedef struct ScreenState ScreenState;
typedef struct ScreenStateRef ScreenStateRef;
typedef struct StaffRoll StaffRoll;
typedef struct StaffRollParams StaffRollParams;

#ifdef __cplusplus
extern "C" {
#endif
void StaffRoll_CallState(const void *f, void *o);
void StaffRoll_Close(void);
int StaffRoll_Draw(StaffRoll *roll);
void StaffRoll_Dtor(StaffRoll *roll, int f);
void StaffRoll_Finish(StaffRoll *roll);
int StaffRoll_IsDone(void);
void StaffRoll_LoadAssets(StaffRoll *roll);
int StaffRoll_LoadPack(StaffRoll *roll);
int StaffRoll_ReleasePack(StaffRoll *roll);
void StaffRoll_SetParam(void *state, const StaffRollParams *staffRollParams);
void StaffRoll_SetPhase(ScreenState *screenState, int x);
int StaffRoll_StaticInit(void);
void StaffRoll_Unload(StaffRoll *roll);
void StaffRoll_Update(int arg0);
void StaffRoll_UpdateMain(StaffRoll *roll);
#ifdef __cplusplus
bool StaffRoll_Open(void);
void StaffRoll_SetState(void *s, MethodPtr v, bool b);
void StaffRoll_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
