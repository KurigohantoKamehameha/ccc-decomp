#include "game/layout_res.h"

extern struct LayoutResEntry g_LayoutRes[];
extern char Script_Dtor[];
void Mem_FreeHeap3(void *); void __vec_delete(void *, int, int, void *, int, int);
void LayoutRes_FreeSlot(int i){ struct LayoutResEntry *r = &g_LayoutRes[i]; if (r->data) { if (r->f10) { Mem_FreeHeap3(r->f10); r->f10 = 0; } if (r->f14) { Mem_FreeHeap3(r->f14); r->f14 = 0; } Mem_FreeHeap3(r->offsets); __vec_delete(r->data, -1, 0xE0, Script_Dtor, 1, 0); r->offsets = 0; r->data = 0; r->id = -1; r->count = 0; } }
