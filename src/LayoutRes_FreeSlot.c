struct LR { int id; int f4; void *f8; void *fC; void *f10; void *f14; };
extern struct LR g_LayoutRes[];
extern char Script_Dtor[];
void Mem_FreeHeap3(void *); void __vec_delete(void *, int, int, void *, int, int);
void LayoutRes_FreeSlot(int i){ struct LR *r = &g_LayoutRes[i]; if (r->fC) { if (r->f10) { Mem_FreeHeap3(r->f10); r->f10 = 0; } if (r->f14) { Mem_FreeHeap3(r->f14); r->f14 = 0; } Mem_FreeHeap3(r->f8); __vec_delete(r->fC, -1, 0xE0, Script_Dtor, 1, 0); r->f8 = 0; r->fC = 0; r->id = -1; r->f4 = 0; } }
