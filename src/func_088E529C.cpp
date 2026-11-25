/* 0x088E529C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets the 4-byte struct at +0x184 of one element. */
struct S4 { int v; };
struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[29]; float f94; int pad98[6]; float fB0; int padB4[52]; S4 f184; int pad188[22]; };
struct Grp { char pad[0x84]; int n; El* e; };
extern "C" void func_088E529C(Grp* g, int idx, S4 v){ if (g && g->e && idx >= 0 && idx < g->n) { El* e = &g->e[idx]; e->f184 = v; } }
