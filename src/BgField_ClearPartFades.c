#include "game/save.h"
#include "game/bg_field.h"
struct E { int state; char on; unsigned char instant; char b[2]; float alpha; char c[0x1C - 0xC]; };
struct X { int a, b; int design; int flags, tiles; struct E *entries; };

int DesignData_GetPartCount(int);
void BgField_ClearPartFades(struct BgField *o){ struct X *x; if (!(g_GameState.flags & 0x40)) return; if (!(x = o->map)) return; { struct E *e = x->entries; int i, n = DesignData_GetPartCount(x->design); for (i = 0; i < n; i++) { e[i].state = 0; e[i].instant = 0; e[i].alpha = 0.0f; } } }
