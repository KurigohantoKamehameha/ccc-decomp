struct Ent { void* p0; int id; int f8; void* fC; };
extern "C" Ent g_ResTable[256];
extern "C" void* ResTable_LoadFile(void*, Ent*, int);
extern "C" void* ResTable_Add(void* a, int id){ int i; Ent* e; for (i = 0, e = g_ResTable; i < 256; i++, e++) { if (e->fC == 0) break; if (e->id == id) return 0; } if (i == 256) return 0; return ResTable_LoadFile(a, e, id); }
