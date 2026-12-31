#ifndef GAME_TREASURE_FUNCS_H
#define GAME_TREASURE_FUNCS_H

#include "game/addr.h"

typedef struct Script Script;
typedef struct TreasureEntry TreasureEntry;

#ifdef __cplusplus
extern "C" {
#endif
int Treasure_GetMessageKind(int itemKind, int itemId, int isFull);
TreasureEntry *Treasure_GetTable(void);
unsigned int Treasure_GiveItem(unsigned int itemKind, unsigned int itemId, unsigned int amount);
void Treasure_Init(void);
Addr Treasure_Load(Addr path);
int Treasure_Open(Addr unused, int shapeId);
int Treasure_OpenByGroup(Script *script, int groupId);
void Treasure_Release(void);
void Treasure_SetTextVars(int itemKind, int itemId, int amount);
#ifdef __cplusplus
}
#endif

#endif
