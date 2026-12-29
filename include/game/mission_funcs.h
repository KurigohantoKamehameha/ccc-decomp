#ifndef GAME_MISSION_FUNCS_H
#define GAME_MISSION_FUNCS_H

#include "game/bool.h"
#include "game/screen_state.h"

typedef struct Mission Mission;

#ifdef __cplusplus
extern "C" {
#endif
void Mission_CallState(const Mission *mission, Mission *mission2);
void Mission_Close(void);
int Mission_Ctor(Mission *mission, unsigned int kind);
void Mission_Draw(Mission *mission);
void Mission_Dtor(Mission *mission, int f);
void Mission_Finish(Mission *mission);
int Mission_IsDone(void);
void Mission_LoadAssets(Mission *mission);
void Mission_SetPhase(ScreenState *screenState, int x);
void Mission_StaticInit(void);
void Mission_Unload(Mission *mission);
void Mission_Update(Mission *mission);
void Mission_UpdateMotion(Mission *menu);
#ifdef __cplusplus
bool Mission_IsState(ScreenState *state, ScreenStateFunc method);
bool Mission_Open(int a);
void Mission_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void Mission_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool Mission_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
