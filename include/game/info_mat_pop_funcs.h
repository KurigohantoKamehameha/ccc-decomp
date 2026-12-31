#ifndef GAME_INFO_MAT_POP_FUNCS_H
#define GAME_INFO_MAT_POP_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct InfoMatPop InfoMatPop;

#ifdef __cplusplus
extern "C" {
#endif
void InfoMatPop_CallState(const void *state, InfoMatPop *o);
void InfoMatPop_Close(void);
InfoMatPop *InfoMatPop_Ctor(InfoMatPop *menu, int kind, int selection, int arg);
void InfoMatPop_Draw(InfoMatPop *o);
void InfoMatPop_Dtor(InfoMatPop *pop, int flags);
unsigned int InfoMatPop_GetFlagTables(UAddr param_1, unsigned int *param_2, unsigned int *param_3);
int InfoMatPop_GetIndex(int charaId);
unsigned int InfoMatPop_GetLastFlag(unsigned int id, unsigned int *flag);
int InfoMatPop_IdToIndex(int charaId);
unsigned int InfoMatPop_IndexToId(UAddr index);
int InfoMatPop_IsOpen(void);
unsigned char InfoMatPop_LoadAssets(void);
void InfoMatPop_Open(int kind, int selection);
void InfoMatPop_OpenEx(int kind, int selection);
void InfoMatPop_SetPhase(ScreenState *screenState, int phase);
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
