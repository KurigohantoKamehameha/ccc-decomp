#include "game/save.h"
struct E { int f0; char a; unsigned char f5; char b[2]; float f8; char c[0x1C - 0xC]; };
struct X { int a, b; int f8; int c, d; struct E *f14; };
struct O { char p[0xC]; struct X *fC; };
int DesignData_GetPartCount(int);
void BgField_ClearPartFades(struct O *o){ struct X *x; if (!(g_GameState.flags & 0x40)) return; if (!(x = o->fC)) return; { struct E *e = x->f14; int i, n = DesignData_GetPartCount(x->f8); for (i = 0; i < n; i++) { e[i].f0 = 0; e[i].f5 = 0; e[i].f8 = 0.0f; } } }
