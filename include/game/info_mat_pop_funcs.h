#ifndef GAME_INFO_MAT_POP_FUNCS_H
#define GAME_INFO_MAT_POP_FUNCS_H

#include "game/bool.h"
#include "game/screen_state.h"

typedef struct InfoMatPop InfoMatPop;

#ifdef __cplusplus
extern "C" {
#endif
void InfoMatPop_CallState(const void *f, InfoMatPop *o);
void InfoMatPop_Close(void);
InfoMatPop *InfoMatPop_Ctor(InfoMatPop *menu, int kind, int selection, int arg);
void InfoMatPop_Draw(InfoMatPop *o);
void InfoMatPop_Dtor(InfoMatPop *pop, int f);
unsigned int InfoMatPop_GetFlagTables(unsigned int param_1, unsigned int *param_2, unsigned int *param_3);
int InfoMatPop_GetIndex(int a);
unsigned int InfoMatPop_GetLastFlag(unsigned int param_1, unsigned int *param_2);
int InfoMatPop_IdToIndex(int a);
unsigned int InfoMatPop_IndexToId(unsigned int param_1);
int InfoMatPop_IsOpen(void);
unsigned char InfoMatPop_LoadAssets(void);
void InfoMatPop_Open(int kind, int selection);
void InfoMatPop_OpenEx(int kind, int selection);
void InfoMatPop_SetPhase(ScreenState *screenState, int x);
void InfoMatPop_StaticInit(void);
void InfoMatPop_Unload(void);
void InfoMatPop_Update(InfoMatPop *infoMatPop);
void InfoMatPop_UpdateOpen(InfoMatPop *pop);
#ifdef __cplusplus
void InfoMatPop_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void InfoMatPop_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
}
#endif

#endif
