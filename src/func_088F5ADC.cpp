/* 0x088F5ADC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Model: short at +0x1E of 32-byte entry i, or 0. */
struct E32 { int w[7]; short h1C; short h1E; };
struct E48 { int w[12]; };
struct E96 { int pad[10]; int f28; int f2C; int pad30[8]; int f50; int pad54[3]; };
struct Mdl { int f0; int n4; int n8; int nC; E32* e10; E48* e14; E96* e18; };
extern "C" int func_088F5ADC(Mdl* m, int i){ if (i < m->n4) return m->e10[i].h1E; return 0; }
