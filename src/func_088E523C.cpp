/* 0x088E523C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Returns the 4-byte value at +0x184 of one element (a 4-byte struct, so the -1 fallback goes through the stack). */
struct S4 { int v; };
struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[29]; float f94; int pad98[6]; float fB0; int padB4[52]; S4 f184; int pad188[22]; };
struct Grp { char pad[0x84]; int n; El* e; };
extern "C" S4 func_088E523C(Grp* g, int idx){ S4 r; if (!g || !g->e || idx < 0 || idx >= g->n) { r.v = -1; return r; } return g->e[idx].f184; }
