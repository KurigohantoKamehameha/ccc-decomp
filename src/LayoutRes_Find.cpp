struct Ent { int id; int f4; int f8; int fC; int f10; int f14; };
extern "C" Ent g_LayoutRes[256];
extern "C" Ent* LayoutRes_Find(int id){ Ent* e = g_LayoutRes; int i; for (i = 0; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i == 256) return 0; return e; }
