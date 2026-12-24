#ifndef GAME_RES_TABLE_FUNCS_H
#define GAME_RES_TABLE_FUNCS_H

struct ResTableEntry;

extern "C" {
void *ResTable_Add(const char *a, int id);
void ResTable_FreeSlot(int i);
ResTableEntry *ResTable_Get(int id);
double *ResTable_GetItem(int id, int k);
void ResTable_InitStatic(void);
int ResTable_LoadFile(const char *path, ResTableEntry *resTableEntry, int a2);
void ResTable_Remove(int id);
}

#endif
