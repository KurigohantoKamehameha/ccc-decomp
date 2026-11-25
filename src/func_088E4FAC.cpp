/* 0x088E4FAC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Address of field +0x1A0 of element i; returns 1 on success. */
struct E { char pad[0x10]; int f10; char pad2[0x1A0 - 0x14]; int f1A0; char pad3[0x1D0 - 0x1A4]; float v[3]; char pad4[0x1E0 - 0x1DC]; };
struct G { char pad[0x84]; int count; E* items; };
extern "C" int func_088E4FAC(G* g, int i, int** out){ if (g && g->items && i >= 0) { *out = &g->items[i].f1A0; return 1; } return 0; }
