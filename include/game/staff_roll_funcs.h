#ifndef GAME_STAFF_ROLL_FUNCS_H
#define GAME_STAFF_ROLL_FUNCS_H

struct MethodPtr;
struct ScreenState;
struct ScreenStateRef;
struct StaffRoll;
struct StaffRollParams;

extern "C" {
void StaffRoll_CallState(const void *f, void *o);
void StaffRoll_Close(void);
int StaffRoll_Draw(StaffRoll *roll);
void StaffRoll_Dtor(StaffRoll *roll, int f);
void StaffRoll_Finish(StaffRoll *roll);
int StaffRoll_IsDone(void);
void StaffRoll_LoadAssets(StaffRoll *roll);
int StaffRoll_LoadPack(StaffRoll *roll);
bool StaffRoll_Open(void);
int StaffRoll_ReleasePack(StaffRoll *roll);
void StaffRoll_SetParam(void *state, const StaffRollParams *staffRollParams);
void StaffRoll_SetPhase(ScreenState *screenState, int x);
void StaffRoll_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
int StaffRoll_StaticInit(void);
void StaffRoll_Unload(StaffRoll *roll);
void StaffRoll_Update(int arg0);
void StaffRoll_UpdateMain(StaffRoll *roll);
}

#endif
