/* 0x088E4DD8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets the two floats at +0x44/+0x64 of one element and flag 0x2000. */
struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[9]; float f44; int pad48[7]; float f64; int pad68[90]; float f1D0[3]; int pad1DC; };
struct Grp { char pad[0x84]; int n; El* e; };
extern "C" void func_088E4DD8(Grp* g, int idx, const float* v){ if (g && g->e && idx >= 0) { El* e = &g->e[idx]; e->f44 = v[0]; e->f64 = v[1]; e->flags |= 0x2000; } }
