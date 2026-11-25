/* 0x088F5A70 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Model: number of 96-byte nodes (+0xC), 0 for null. */
struct E32 { int w[7]; short h1C; short h1E; };
struct E48 { int w[12]; };
struct E96 { int pad[10]; int f28; int f2C; int pad30[8]; int f50; int pad54[3]; };
struct Mdl { int f0; int n4; int n8; int nC; E32* e10; E48* e14; E96* e18; };
extern "C" int func_088F5A70(Mdl* m){ if (m) return m->nC; return 0; }
