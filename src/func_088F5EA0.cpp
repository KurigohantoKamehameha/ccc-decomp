/* 0x088F5EA0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Allocates an array of one pointer per 48-byte entry of a model. */
struct E32 { int w[7]; short h1C; short h1E; };
struct E48 { int w[12]; };
struct E96 { int pad[10]; int f28; int f2C; int pad30[8]; int f50; int pad54[3]; };
struct Mdl { int f0; int n4; int n8; int nC; E32* e10; E48* e14; E96* e18; };
extern "C" void* func_088E19DC(unsigned int);
extern "C" void* func_088F5EA0(Mdl* m){ if (m) return func_088E19DC(m->n8 * 4); return 0; }
