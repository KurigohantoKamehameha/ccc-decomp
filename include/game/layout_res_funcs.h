#ifndef GAME_LAYOUT_RES_FUNCS_H
#define GAME_LAYOUT_RES_FUNCS_H

typedef struct LayoutResEntry LayoutResEntry;

#ifdef __cplusplus
extern "C" {
#endif
void LayoutRes_FreeSlot(int i);
int LayoutRes_InitTable(void);
void *LayoutRes_Load(const char *a, int id, void *b);
int LayoutRes_LoadScripts(void *file, LayoutResEntry *mgr, int a2, int n);
void LayoutRes_Unload(int id);
#ifdef __cplusplus
}
#endif

#endif
