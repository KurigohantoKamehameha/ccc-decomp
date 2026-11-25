/* 0x088E4D58 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Copies a float[3] (+0x1D0) of element i. */
struct E { char pad[0x10]; int f10; char pad2[0x1A0 - 0x14]; int f1A0; char pad3[0x1D0 - 0x1A4]; float v[3]; char pad4[0x1E0 - 0x1DC]; };
struct G { char pad[0x84]; int count; E* items; };
extern "C" void func_088E4D58(G* g, int i, float* out){ E* e = &g->items[i]; out[0] = e->v[0]; out[1] = e->v[1]; out[2] = e->v[2]; }
