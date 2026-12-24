#ifndef GAME_EQUIP_MENU_FUNCS_H
#define GAME_EQUIP_MENU_FUNCS_H

#include "game/screen_state.h"

typedef struct EquipMenu EquipMenu;
typedef struct EquipMenuParams EquipMenuParams;
typedef struct EquipMenuView EquipMenuView;
typedef struct EquipParam EquipParam;
typedef struct Vec2 Vec2;

#ifdef __cplusplus
extern "C" {
#endif
void EquipMenu_BindMotionParts(char *s);
void EquipMenu_CallState(const void *f, void *o);
void EquipMenu_Close(void);
int EquipMenu_Ctor(EquipMenu *equipMenu, unsigned int param_2, unsigned int param_3);
void EquipMenu_Draw(EquipMenuView *menu);
void EquipMenu_DrawDetail(EquipMenu *equipMenu, EquipParam *equipParam);
void EquipMenu_DrawNumber(void *, const Vec2 *position, int number, int layer);
void EquipMenu_Dtor(EquipMenu *menu, int f);
void EquipMenu_Finish(EquipMenu *menu);
void EquipMenu_HideIcons(void *sArg);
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
void EquipMenu_Update(EquipMenuView *menu);
void EquipMenu_UpdateMain(EquipMenuView *menu);
void EquipMenu_UpdateTab(EquipMenu *menu);
#ifdef __cplusplus
bool EquipMenu_IsState(ScreenState *state, ScreenStateFunc method);
bool EquipMenu_Open(int a, int b);
bool EquipMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
