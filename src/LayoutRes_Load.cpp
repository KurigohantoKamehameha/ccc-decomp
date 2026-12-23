struct Ent { int id; int f4; int f8; int fC; int f10; int f14; };
extern "C" Ent g_LayoutRes[256];
extern "C" void* LayoutRes_LoadScripts(void*, Ent*, int, void*);
extern "C" void* LayoutRes_Load(void* a, int id, void* b){ int i; Ent* e; for (i = 0, e = g_LayoutRes; i < 256; i++, e++) { if (e->fC == 0) break; if (e->id == id) return 0; } if (i == 256) return 0; return LayoutRes_LoadScripts(a, e, id, b); }
