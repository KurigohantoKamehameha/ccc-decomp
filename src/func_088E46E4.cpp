/* 0x088E46E4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Releases the live entry with this id from the table D_08B672D8. */
struct Ent { int id; int f4; int f8; int fC; int f10; int f14; };
extern "C" Ent D_08B672D8[256];
extern "C" void func_088E4630(int);
extern "C" void func_088E46E4(int id){ int i; Ent* e; for (i = 0, e = D_08B672D8; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i != 256) func_088E4630(i); }
