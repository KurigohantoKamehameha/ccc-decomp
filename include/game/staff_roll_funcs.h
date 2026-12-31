#ifndef GAME_STAFF_ROLL_FUNCS_H
#define GAME_STAFF_ROLL_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct StaffRoll StaffRoll;
typedef struct StaffRollParams StaffRollParams;

#ifdef __cplusplus
extern "C" {
#endif
void StaffRoll_CallState(const void *state, void *staffRoll);
void StaffRoll_Close(void);
Addr StaffRoll_Ctor(StaffRoll *roll);
void StaffRoll_Draw(StaffRoll *roll);
void StaffRoll_Dtor(StaffRoll *roll, int flags);
void StaffRoll_Finish(StaffRoll *roll);
int StaffRoll_IsDone(void);
void StaffRoll_LoadAssets(StaffRoll *roll);
void StaffRoll_LoadPack(StaffRoll *roll);
void StaffRoll_ReleasePack(StaffRoll *roll);
void StaffRoll_SetParam(void *state, const StaffRollParams *staffRollParams);
void StaffRoll_SetPhase(ScreenState *screenState, int phase);
void StaffRoll_StaticInit(void);
void StaffRoll_Unload(StaffRoll *roll);
void StaffRoll_Update(StaffRoll *roll);
void StaffRoll_UpdateMain(StaffRoll *roll);
#ifdef __cplusplus
bool StaffRoll_Open(void);
void StaffRoll_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void StaffRoll_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
}
#endif

#endif
