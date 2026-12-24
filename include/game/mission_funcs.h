#ifndef GAME_MISSION_FUNCS_H
#define GAME_MISSION_FUNCS_H

typedef struct MethodPtr MethodPtr;
typedef struct Mission Mission;
typedef struct ScreenState ScreenState;
typedef struct ScreenStateRef ScreenStateRef;

#ifdef __cplusplus
extern "C" {
#endif
void Mission_CallState(const Mission *mission, Mission *mission2);
void Mission_Close(void);
void Mission_Draw(Mission *mission);
void Mission_Dtor(Mission *mission, int f);
void Mission_Finish(Mission *mission);
int Mission_IsDone(void);
void Mission_LoadAssets(Mission *mission);
void Mission_SetPhase(ScreenState *screenState, int x);
int Mission_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void Mission_StaticInit(void);
int Mission_Unload(Mission *mission);
void Mission_Update(Mission *mission);
void Mission_UpdateMotion(Mission *menu);
#ifdef __cplusplus
bool Mission_IsState(Mission *mission, MethodPtr v);
bool Mission_Open(int a);
void Mission_SetState(ScreenState *screenState, MethodPtr v, bool b);
void Mission_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
