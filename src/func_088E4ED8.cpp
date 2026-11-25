/* 0x088E4ED8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets the third word of entry k in the per-element table at +0x1C, if the element is active. */
struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[9]; float f44; int pad48[7]; float f64; int pad68[90]; float f1D0[3]; int pad1DC; };
struct Grp { char pad[0x84]; int n; El* e; };
extern "C" void func_088E4ED8(Grp* g, int idx, int k, int v){ if (g && g->e && idx >= 0 && idx < g->n) { El* e = &g->e[idx]; if (e->flags & 1) { int n = k * 3 + 2; e->f1C[n] = v; } } }
