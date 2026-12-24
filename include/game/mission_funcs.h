#ifndef GAME_MISSION_FUNCS_H
#define GAME_MISSION_FUNCS_H

struct MethodPtr;
struct Mission;
struct ScreenState;
struct ScreenStateRef;

extern "C" {
void Mission_CallState(const Mission *mission, Mission *mission2);
void Mission_Close(void);
void Mission_Draw(Mission *mission);
void Mission_Dtor(Mission *mission, int f);
void Mission_Finish(Mission *mission);
int Mission_IsDone(void);
void Mission_LoadAssets(Mission *mission);
bool Mission_Open(int a);
void Mission_SetPhase(ScreenState *screenState, int x);
void Mission_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
int Mission_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void Mission_StaticInit(void);
int Mission_Unload(Mission *mission);
void Mission_Update(Mission *mission);
void Mission_UpdateMotion(Mission *menu);
}

#endif
