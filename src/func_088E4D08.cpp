/* 0x088E4D08 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Field +0x10 of element i, or -1. */
struct E { char pad[0x10]; int f10; char pad2[0x1CC]; };
struct G { char pad[0x84]; int count; E* items; };
extern "C" int func_088E4D08(G* g, int i){ if (!g || !g->items || i < 0) return -1; return g->items[i].f10; }
