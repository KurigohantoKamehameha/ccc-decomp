struct El { int flags; int f4; int pad8[2]; int f10; int pad14[2]; int* f1C; int pad20[9]; float f44; int pad48[7]; float f64; int pad68[90]; float f1D0[3]; int pad1DC; };
struct Grp { char pad[0x84]; int n; El* e; };
extern "C" void Mob_SetPartFrame(Grp* g, int idx, int v){ if (g && g->e && idx >= 0 && idx < g->n) { El* e = &g->e[idx]; e->f4 = v << 16; } }
