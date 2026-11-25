/* 0x088F03DC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Looks up id (< 0x400) in the 128-slot table D_08B6ABC0 through the index D_08B69BC0, scanning when the index is -1. */
struct E16 { int id; int a; int f8; int c; };
extern "C" int D_08B69BC0[0x400];
extern "C" E16 D_08B6ABC0[128];
extern "C" E16* func_088F03DC(int id){ int k; if (id == -1 || id < 0 || id >= 0x400) return 0; k = D_08B69BC0[id]; if (k == -1) { int i; E16* e; for (i = 0, e = D_08B6ABC0; i < 128; i++, e++) { if (e->id == id) return e; } return 0; } return &D_08B6ABC0[k]; }
