struct Ent { int id; int f4; int f8; int fC; int f10; int f14; };
extern "C" Ent g_LayoutRes[256];
extern "C" void LayoutRes_FreeSlot(int);
extern "C" void LayoutRes_Unload(int id){ int i; Ent* e; for (i = 0, e = g_LayoutRes; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i != 256) LayoutRes_FreeSlot(i); }
