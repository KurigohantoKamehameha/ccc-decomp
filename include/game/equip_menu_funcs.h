#ifndef GAME_EQUIP_MENU_FUNCS_H
#define GAME_EQUIP_MENU_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct EquipMenu EquipMenu;
typedef struct EquipMenuParams EquipMenuParams;
typedef struct EquipParam EquipParam;
typedef struct Vec2 Vec2;

#ifdef __cplusplus
extern "C" {
#endif
void EquipMenu_BindMotionParts(EquipMenu *menu);
void EquipMenu_CallState(const void *state, void *menu);
void EquipMenu_Close(void);
Addr EquipMenu_Ctor(EquipMenu *menu, unsigned int savedScroll, unsigned int savedRow);
void EquipMenu_Draw(EquipMenu *menu);
void EquipMenu_DrawDetail(EquipMenu *equipMenu, EquipParam *equipParam);
void EquipMenu_DrawNumber(void *, const Vec2 *position, int number, int layer);
void EquipMenu_Dtor(EquipMenu *menu, int flags);
void EquipMenu_Finish(EquipMenu *menu);
void EquipMenu_HideIcons(EquipMenu *s);
int EquipMenu_IsDone(void);
int EquipMenu_IsFirstListSelected(EquipMenu *menu);
unsigned char EquipMenu_IsReady(void);
int EquipMenu_IsSecondListSelected(EquipMenu *menu);
void EquipMenu_LoadPack(EquipMenu *menu);
void EquipMenu_ReleasePack(EquipMenu *menu);
void EquipMenu_SetParam(ScreenState *state, const EquipMenuParams *equipMenuParams);
void EquipMenu_Start(void);
void EquipMenu_StaticInit(void);
void EquipMenu_Trap(void);
void EquipMenu_Update(EquipMenu *menu);
void EquipMenu_UpdateMain(EquipMenu *menu);
void EquipMenu_UpdateTab(EquipMenu *menu);
#ifdef __cplusplus
bool EquipMenu_IsState(ScreenState *state, ScreenStateFunc method);
bool EquipMenu_Open(int mode, int arg);
bool EquipMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
