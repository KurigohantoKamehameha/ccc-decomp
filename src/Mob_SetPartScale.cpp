struct S4 { int v; };
struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[29]; float f94; int pad98[6]; float fB0; int padB4[52]; S4 f184; int pad188[22]; };
struct Grp { char pad[0x84]; int n; El* e; };
extern "C" void Mob_SetPartScale(Grp* g, int idx, const float* v){ if (g && g->e && idx >= 0 && idx < g->n) { El* e = &g->e[idx]; e->f94 = v[0]; e->fB0 = v[1]; } }
