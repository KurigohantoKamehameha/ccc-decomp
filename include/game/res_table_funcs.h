#ifndef GAME_RES_TABLE_FUNCS_H
#define GAME_RES_TABLE_FUNCS_H

#include "game/addr.h"

typedef struct MobAnimEntry MobAnimEntry;
typedef struct ResTableEntry ResTableEntry;

#ifdef __cplusplus
extern "C" {
#endif
void *ResTable_Add(const char *path, int id);
void ResTable_FreeSlot(int slotIndex);
ResTableEntry *ResTable_Get(int id);
MobAnimEntry *ResTable_GetItem(int id, int index);
void ResTable_InitStatic(void);
Addr ResTable_LoadFile(const char *path, ResTableEntry *resTableEntry, int id);
void ResTable_Remove(int id);
#ifdef __cplusplus
}
#endif

#endif
