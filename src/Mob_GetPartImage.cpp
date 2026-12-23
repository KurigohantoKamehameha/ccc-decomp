struct S4 { int v; };
struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[29]; float f94; int pad98[6]; float fB0; int padB4[52]; S4 f184; int pad188[22]; };
struct Grp { char pad[0x84]; int n; El* e; };
extern "C" int Mob_GetPartImage(Grp* g, int idx, int k){ El* e; int n; if (!g || !g->e || idx < 0 || k < 0) return -1; e = &g->e[idx]; if (!(e->flags & 1)) return -1; n = k * 3 + 2; return e->f1C[n]; }
