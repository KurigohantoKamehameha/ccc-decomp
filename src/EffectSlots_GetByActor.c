#include "game/funcs.h"
#include "game/protos.h"
typedef struct X { char p[0xF0]; int id; } X;
typedef struct E { int a; X *x; int b, c; } E;
extern E g_EffectSlots[0x24];
X *EffectSlots_GetByActor(int a, int nth){ int n = 0; X *r = 0; int id = Actor_FindByName(a); int i; for (i = 0; i < 0x24; i++) { if (g_EffectSlots[i].x && g_EffectSlots[i].x->id == id) { if (n == nth) { r = g_EffectSlots[i].x; break; } n++; } } return r; }
