/* 0x088E4C88 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Flips field +0x10 of every element (negated then minus 1, the same as ~x). */
struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[9]; float f44; int pad48[7]; float f64; int pad68[90]; float f1D0[3]; int pad1DC; };
struct Grp { char pad[0x84]; int n; El* e; };
extern "C" void func_088E4C88(Grp* g){ int i; for (i = 0; i < g->n; i++) { El* e = &g->e[i]; e->f10 = -e->f10; e->f10--; } }
