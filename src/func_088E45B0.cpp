/* 0x088E45B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Registers a new entry under id in the 256-slot table D_08B672D8 (fails if the id exists or the table is full). */
struct Ent { int id; int f4; int f8; int fC; int f10; int f14; };
extern "C" Ent D_08B672D8[256];
extern "C" void* func_088E43D8(void*, Ent*, int, void*);
extern "C" void* func_088E45B0(void* a, int id, void* b){ int i; Ent* e; for (i = 0, e = D_08B672D8; i < 256; i++, e++) { if (e->fC == 0) break; if (e->id == id) return 0; } if (i == 256) return 0; return func_088E43D8(a, e, id, b); }
