/* 0x089485DC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct FU { unsigned f; char pad[0x1DC]; int v; };
struct FT { int x; struct FU *u; };
extern "C" void func_089485DC(struct FT *t, int v){ if (t) { struct FU *u = t->u; u->v = v; u->f |= 0x80; } }
