/* 0x088E57B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Finds the live resource with this id in D_08B68AD8, or null. */
struct Ent { void* p0; int id; int f8; void* fC; };
extern "C" Ent D_08B68AD8[256];
extern "C" Ent* func_088E57B0(int id){ Ent* e = D_08B68AD8; int i; for (i = 0; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i == 256) return 0; return e; }
