/* 0x088F0454 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * First free slot (id -1, no data) of the table D_08B6ABC0, with its index. */
struct E16 { int id; int a; int f8; int c; };
extern "C" int D_08B69BC0[0x400];
extern "C" E16 D_08B6ABC0[128];
extern "C" E16* func_088F0454(int* out){ int i; E16* e; for (i = 0, e = D_08B6ABC0; i < 128; i++, e++) { if (e->id == -1 && e->f8 == 0) break; } if (i == 128) return 0; if (out) *out = i; return e; }
