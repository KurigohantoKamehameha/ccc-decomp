/* 0x088F5B08 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Model: 48-byte entry i, or null. */
struct E32 { int w[7]; short h1C; short h1E; };
struct E48 { int w[12]; };
struct E96 { int pad[10]; int f28; int f2C; int pad30[8]; int f50; int pad54[3]; };
struct Mdl { int f0; int n4; int n8; int nC; E32* e10; E48* e14; E96* e18; };
extern "C" E48* func_088F5B08(Mdl* m, int i){ if (i < m->n8) return &m->e14[i]; return 0; }
