/* 0x088E4D88 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets the 3-float vector at +0x1D0 of one element. */
struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[9]; float f44; int pad48[7]; float f64; int pad68[90]; float f1D0[3]; int pad1DC; };
struct Grp { char pad[0x84]; int n; El* e; };
extern "C" void func_088E4D88(Grp* g, int idx, const float* v){ if (g && g->e && idx >= 0 && v) { El* e = &g->e[idx]; e->f1D0[0] = v[0]; e->f1D0[1] = v[1]; e->f1D0[2] = v[2]; } }
