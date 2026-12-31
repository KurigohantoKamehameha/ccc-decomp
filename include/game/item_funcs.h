#ifndef GAME_ITEM_FUNCS_H
#define GAME_ITEM_FUNCS_H

#include "game/ref.h"

typedef struct ItemParam ItemParam;

#ifdef __cplusplus
extern "C" {
#endif
int Item_Count(void);
int Item_CountOwned(void);
int Item_CountOwnedInCategory(int category);
ItemParam *Item_Find(int category, int id);
int Item_FindOwned(int group, int id, const ItemParam **entry, int *quantity);
ItemParam *Item_GetByIndex(unsigned int index);
int Item_GetIconImage(int kind, int id);
int Item_GetIconKind(int kind, int id);
void *Item_GetInv(int kind, int id);
int Item_GetOwned(int index, const ItemParam **itemParam, int *outCount);
void *Item_GetOwnedInCategory(int n, int category, int *count);
int Item_GetScriptIndex(unsigned int category, int id);
int Item_HasRoundItem(int itemSlot);
int Item_IsInFlag42List(int category, int id);
unsigned int Item_IsOwned(int category, int id);
int Item_IsPlayerCostume(int category, int id, int playerId);
int Item_IsRoomCostume(int category, int id, int playerId);
int Item_IsRoomExtra(int category, int id, int playerId);
unsigned int Item_IsServantCostume(int category, unsigned int id, int servantId);
#ifdef __cplusplus
}
#endif

#endif
