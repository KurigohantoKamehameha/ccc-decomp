#ifndef GAME_SHOP_FUNCS_H
#define GAME_SHOP_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct EquipParam EquipParam;
typedef struct ItemParam ItemParam;
typedef struct Shop Shop;
typedef struct ShopParams ShopParams;
typedef struct ShopSlot ShopSlot;
typedef struct Vec2 Vec2;

#ifdef __cplusplus
extern "C" {
#endif
void Shop_ApplyTransaction(ShopSlot *slot);
void Shop_CallState(const void *state, Shop *shop);
int Shop_CanBuyEquip(EquipParam *item, int count, int *remaining);
int Shop_CanBuyItem(ItemParam *item, int count, int *remaining);
unsigned char Shop_CanSellEquip(EquipParam *equip);
int Shop_CanSellItem(ItemParam *item);
void Shop_Close(void);
int Shop_CountStockedEquips(Shop *shop);
int Shop_CountStockedItems(Shop *shop);
void Shop_Draw(Shop *shop);
void Shop_DrawCategoryMenu(Shop *shop);
void Shop_DrawCenteredText(Shop *shop);
void Shop_DrawConfirm(Shop *shop);
void Shop_DrawConfirmText(Shop *s, int quantity, int owned, int cost, int moneyLeft, int textId, const char *extra);
void Shop_DrawCounter(void *, const Vec2 *position, int number, int layer);
void Shop_DrawDetail(Shop *shop);
void Shop_DrawEquipConfirm(Shop *shop);
void Shop_DrawEquipList(Shop *shop);
void Shop_DrawEquipSlots(Shop *shop);
void Shop_DrawItemConfirm(Shop *shop);
void Shop_DrawItemList(Shop *shop);
void Shop_DrawMoney(Shop *menu);
void Shop_DrawOwnedCount(Shop *shop);
void Shop_DrawTopMenu(Shop *shop);
void *Shop_GetEquipAt(Shop *cat, int n);
Addr Shop_GetInstance(void);
void *Shop_GetItemAt(Shop *cat, int n);
int Shop_GetSoldOutFlag(int a, int b);
int Shop_IsEntryAvailable(void *self, int index);
int Shop_IsItemEntryKind2(Shop *shop, ItemParam *item);
int Shop_IsSoldOut(int category, int id);
int Shop_IsStockFull(int category, int id);
void *Shop_LoadAssets(Shop *menu);
int Shop_Open(void);
void Shop_PlayCategoryVoice(Shop *shop);
void Shop_PlayCharacterVoice(Shop *shop);
void Shop_PlayFirstVoice(Shop *menu);
void Shop_PlayRandomVoice3(Shop *shop);
void Shop_PlayRandomVoice5(Shop *shop);
void Shop_ReleasePack(void);
int Shop_RequestPack(void);
void Shop_SelectNext(Shop *shop);
void Shop_SelectPrev(Shop *shop);
void Shop_SetModeImage(Shop *shop);
void Shop_SetParam(void *o, const ShopParams *shopParams);
void Shop_SetPhase(ScreenState *screenState, int x);
void Shop_SetSoldOut(int category, int id);
void Shop_SetupEquipList(Shop *s, int motion);
void Shop_SetupItemList(Shop *s, int motion);
void Shop_StaticInit(void);
void Shop_Update(Shop *menu);
void Shop_UpdateCategoryMenu(Shop *shop);
void Shop_UpdateCount(Shop *s, int have, int price, int x, int y);
void Shop_UpdateEquipList(Shop *shop);
void Shop_UpdateItemList(Shop *shop);
void Shop_UpdateTabAndHelpIcons(Shop *shop);
void Shop_UpdateTopMenu(Shop *s);
#ifdef __cplusplus
bool Shop_IsPrevState(ScreenState *state, ScreenStateFunc method);
bool Shop_IsState(ScreenState *state, ScreenStateFunc method);
bool Shop_PrevStateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
void Shop_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void Shop_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool Shop_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
