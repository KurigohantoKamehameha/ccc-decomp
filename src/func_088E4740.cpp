/* 0x088E4740 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Finds the live entry with this id in the table D_08B672D8, or null. */
struct Ent { int id; int f4; int f8; int fC; int f10; int f14; };
extern "C" Ent D_08B672D8[256];
extern "C" Ent* func_088E4740(int id){ Ent* e = D_08B672D8; int i; for (i = 0; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i == 256) return 0; return e; }
