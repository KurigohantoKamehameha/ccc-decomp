/* 0x088E4D40 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Element count, 0 for NULL. */
struct E { char pad[0x10]; int f10; char pad2[0x1A0 - 0x14]; int f1A0; char pad3[0x1D0 - 0x1A4]; float v[3]; char pad4[0x1E0 - 0x1DC]; };
struct G { char pad[0x84]; int count; E* items; };
extern "C" int func_088E4D40(G* g){ if (g) return g->count; return 0; }
