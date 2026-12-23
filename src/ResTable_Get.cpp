struct Ent { void* p0; int id; int f8; void* fC; };
extern "C" Ent g_ResTable[256];
extern "C" Ent* ResTable_Get(int id){ Ent* e = g_ResTable; int i; for (i = 0; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i == 256) return 0; return e; }
