/* 0x088E5674 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Registers a resource under id in the 256-slot table D_08B68AD8 (fails if the id exists or the table is full). */
struct Ent { void* p0; int id; int f8; void* fC; };
extern "C" Ent D_08B68AD8[256];
extern "C" void* func_088E54A8(void*, Ent*, int);
extern "C" void* func_088E5674(void* a, int id){ int i; Ent* e; for (i = 0, e = D_08B68AD8; i < 256; i++, e++) { if (e->fC == 0) break; if (e->id == id) return 0; } if (i == 256) return 0; return func_088E54A8(a, e, id); }
