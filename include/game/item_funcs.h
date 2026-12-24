#ifndef GAME_ITEM_FUNCS_H
#define GAME_ITEM_FUNCS_H

typedef struct ItemParam ItemParam;
typedef struct ItemView ItemView;

#ifdef __cplusplus
extern "C" {
#endif
int Item_Count(void);
int Item_CountOwned(void);
int Item_CountOwnedInCategory(int cat);
ItemParam *Item_Find(int a, int b);
int Item_FindOwned(int group, int id, const ItemView **entry, int *quantity);
ItemParam *Item_GetByIndex(unsigned int id);
int Item_GetIconImage(int arg0, int arg1);
int Item_GetIconKind(int kind, int id);
void *Item_GetInv(int kind, int id);
int Item_GetOwned(int p0, const ItemParam **itemParam, int *arg2);
void *Item_GetOwnedInCategory(int n, int category, int *count);
int Item_GetScriptIndex(unsigned int p0, int p1);
int Item_HasRoundItem(int itemSlot);
int Item_IsInFlag42List(int a, int b);
unsigned int Item_IsOwned(int param_1, int param_2);
int Item_IsPlayerCostume(int a, int b, int w);
int Item_IsRoomCostume(int arg0, int arg1, int arg2);
int Item_IsRoomExtra(int a, int b, int w);
unsigned int Item_IsServantCostume(int param_1, unsigned int param_2, int param_3);
#ifdef __cplusplus
}
#endif

#endif
