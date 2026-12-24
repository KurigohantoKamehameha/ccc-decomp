#ifndef GAME_ITEM_MENU_FUNCS_H
#define GAME_ITEM_MENU_FUNCS_H

typedef struct ItemMenu ItemMenu;
typedef struct ItemMenuParams ItemMenuParams;
typedef struct MethodPtr MethodPtr;
typedef struct ScreenState ScreenState;
typedef struct ScreenStateRef ScreenStateRef;

#ifdef __cplusplus
extern "C" {
#endif
void ItemMenu_CallState(const void *f, void *o);
void ItemMenu_Close(void);
int ItemMenu_CountEquips(ItemMenu *itemMenu, int b, int c, int d);
int ItemMenu_CountItems(ItemMenu *itemMenu);
void ItemMenu_Draw(ItemMenu *itemMenu);
void ItemMenu_DrawDetail(ItemMenu *itemMenu);
void ItemMenu_DrawList(ItemMenu *itemMenu);
void ItemMenu_Dtor(ItemMenu *menu, int f);
void ItemMenu_Finish(ItemMenu *menu);
int ItemMenu_GetEquipAt(int p0, int p1, int count);
int ItemMenu_GetItemAt(int p0, int p1, int *arg2);
int ItemMenu_IsDone(void);
int ItemMenu_IsReady(void);
void ItemMenu_LoadAssets(ItemMenu *menu);
void ItemMenu_LoadPack(ItemMenu *menu);
int ItemMenu_ReleasePack(ItemMenu *menu);
void ItemMenu_SetParam(void *state, const ItemMenuParams *itemMenuParams);
void ItemMenu_SetPhase(ScreenState *screenState, int x);
void ItemMenu_Start(void);
int ItemMenu_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void ItemMenu_StaticInit(void);
int ItemMenu_Unload(ItemMenu *menu);
void ItemMenu_Update(ItemMenu *itemMenu);
void ItemMenu_UpdateClose(void *sArg);
void ItemMenu_UpdateMain(ItemMenu *menu);
void ItemMenu_UpdateOpen(void *sArg);
#ifdef __cplusplus
bool ItemMenu_IsState(void *s, MethodPtr v);
bool ItemMenu_Open(void);
void ItemMenu_SetState(void *s, MethodPtr v, bool b);
void ItemMenu_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
