/* 0x088F59A8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Loads a model file and fixes up its three entry-array pointers (after the 0x20-byte header). */
struct E32 { int w[8]; };
struct E48 { int w[12]; };
struct E96 { int w[24]; };
struct Mdl { int f0; int n4; int n8; int nC; E32* e10; E48* e14; E96* e18; int f1C; };
extern "C" Mdl* func_0890C820(void*, int, int, int, int, int);
extern "C" Mdl* func_088F59A8(void* src){ Mdl* m = func_0890C820(src, 0, 0, -1, 0, 0); if (!m) return 0; m->e10 = (E32*)(m + 1); m->e14 = (E48*)(m->e10 + m->n4); m->e18 = (E96*)(m->e14 + m->n8); return m; }
