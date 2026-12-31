#ifndef GAME_LAYOUT_RES_FUNCS_H
#define GAME_LAYOUT_RES_FUNCS_H

#include "game/addr.h"

typedef struct LayoutResEntry LayoutResEntry;

#ifdef __cplusplus
extern "C" {
#endif
void LayoutRes_FreeSlot(int slot);
int LayoutRes_InitTable(void);
void *LayoutRes_Load(const char *file, int id, int count);
Addr LayoutRes_LoadScripts(void *file, LayoutResEntry *entry, int a2, int n);
void LayoutRes_Unload(int id);
#ifdef __cplusplus
}
#endif

#endif
