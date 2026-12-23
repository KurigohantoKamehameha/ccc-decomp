#include "game/funcs.h"
#include "game/protos.h"
typedef struct X { char p[0xF0]; int id; } X;
typedef struct E { int a; X *x; int b, c; } E;
extern E D_08B6CB00[0x24];
int EffectSlots_CountByActor(int a){ int n = 0; int id = Actor_FindByName(a); int i; for (i = 0; i < 0x24; i++) { if (D_08B6CB00[i].x && D_08B6CB00[i].x->id == id) n++; } return n; }
