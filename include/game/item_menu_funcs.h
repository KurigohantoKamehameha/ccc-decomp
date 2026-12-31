#ifndef GAME_ITEM_MENU_FUNCS_H
#define GAME_ITEM_MENU_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct ItemMenu ItemMenu;
typedef struct ItemMenuParams ItemMenuParams;

#ifdef __cplusplus
extern "C" {
#endif
void ItemMenu_CallState(const void *state, void *menu);
void ItemMenu_Close(void);
int ItemMenu_CountEquips(ItemMenu *itemMenu);
int ItemMenu_CountItems(ItemMenu *itemMenu);
Addr ItemMenu_Ctor(ItemMenu *menu);
void ItemMenu_Draw(ItemMenu *itemMenu);
void ItemMenu_DrawDetail(ItemMenu *itemMenu);
void ItemMenu_DrawList(ItemMenu *itemMenu);
void ItemMenu_Dtor(ItemMenu *menu, int flags);
void ItemMenu_Finish(ItemMenu *menu);
Addr ItemMenu_GetEquipAt(Addr unused, int index, Addr count);
Addr ItemMenu_GetItemAt(Addr unused, int index, int *count);
int ItemMenu_IsDone(void);
int ItemMenu_IsReady(void);
void ItemMenu_LoadAssets(ItemMenu *menu);
void ItemMenu_LoadPack(ItemMenu *menu);
void ItemMenu_ReleasePack(ItemMenu *menu);
void ItemMenu_SetParam(void *state, const ItemMenuParams *itemMenuParams);
void ItemMenu_SetPhase(ScreenState *screenState, int x);
void ItemMenu_Start(void);
void ItemMenu_StaticInit(void);
void ItemMenu_Unload(ItemMenu *menu);
void ItemMenu_Update(ItemMenu *itemMenu);
void ItemMenu_UpdateClose(ItemMenu *itemMenu);
void ItemMenu_UpdateMain(ItemMenu *menu);
void ItemMenu_UpdateOpen(ItemMenu *menu);
#ifdef __cplusplus
bool ItemMenu_IsState(ScreenState *state, ScreenStateFunc method);
bool ItemMenu_Open(void);
void ItemMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void ItemMenu_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool ItemMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
