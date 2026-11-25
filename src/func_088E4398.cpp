/* 0x088E4398 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Resets a 256-entry table (id = -1); returns 1. */
struct S { int id; int a, b, c, d, e; };
extern "C" S D_08B672D8[256];
extern "C" int func_088E4398(void){ int i; for (i = 0; i < 256; i++) { D_08B672D8[i].id = -1; D_08B672D8[i].a = 0; D_08B672D8[i].b = 0; D_08B672D8[i].c = 0; D_08B672D8[i].d = 0; D_08B672D8[i].e = 0; } return 1; }
