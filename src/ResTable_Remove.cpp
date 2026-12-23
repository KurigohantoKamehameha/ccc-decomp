struct Ent { void* p0; int id; int f8; void* fC; };
extern "C" Ent g_ResTable[256];
extern "C" void ResTable_FreeSlot(int);
extern "C" void ResTable_Remove(int id){ int i; Ent* e; for (i = 0, e = g_ResTable; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i != 256) ResTable_FreeSlot(i); }
