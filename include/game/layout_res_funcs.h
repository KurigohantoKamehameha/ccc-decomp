#ifndef GAME_LAYOUT_RES_FUNCS_H
#define GAME_LAYOUT_RES_FUNCS_H

struct LayoutRes;
struct LayoutResEntry;
struct Script;

extern "C" {
int LayoutRes_CenterScripts(int id);
int LayoutRes_CreateVars(LayoutRes *res);
LayoutRes *LayoutRes_Find(int id);
void LayoutRes_FreeSlot(int i);
Script *LayoutRes_Get(int id, int shared);
Script *LayoutRes_GetScript(int id, int bank, unsigned char reset, unsigned char copy);
int LayoutRes_InitTable(void);
void *LayoutRes_Load(const char *a, int id, void *b);
int LayoutRes_LoadScripts(void *file, LayoutResEntry *mgr, int a2, int n);
int LayoutRes_ReturnCopy(int id, Script *copy);
void LayoutRes_Unload(int id);
}

#endif
