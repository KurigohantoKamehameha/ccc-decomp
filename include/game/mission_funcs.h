#ifndef GAME_MISSION_FUNCS_H
#define GAME_MISSION_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct Mission Mission;

#ifdef __cplusplus
extern "C" {
#endif
void Mission_CallState(const Mission *state, Mission *owner);
void Mission_Close(void);
Addr Mission_Ctor(Mission *mission, unsigned int kind);
void Mission_Draw(Mission *mission);
void Mission_Dtor(Mission *mission, int flags);
void Mission_Finish(Mission *mission);
int Mission_IsDone(void);
void Mission_LoadAssets(Mission *mission);
void Mission_SetPhase(ScreenState *screenState, int phase);
void Mission_StaticInit(void);
void Mission_Unload(Mission *mission);
void Mission_Update(Mission *mission);
void Mission_UpdateMotion(Mission *mission);
#ifdef __cplusplus
bool Mission_IsState(ScreenState *state, ScreenStateFunc method);
bool Mission_Open(int kind);
void Mission_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void Mission_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool Mission_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
