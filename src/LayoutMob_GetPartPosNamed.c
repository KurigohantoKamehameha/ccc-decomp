#include "game/vec.h"

struct O { int a; int f4; };
int LayoutMob_FindPart(struct O *, int); void Mob_GetPartPos(int, int, struct Vec4 *);
int LayoutMob_GetPartPosNamed(struct O *o, int k, struct Vec4 *out){ struct Vec4 v; int i = LayoutMob_FindPart(o, k); if (i < 0) return 0; v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; Mob_GetPartPos(o->f4, i, &v); out->x = v.x; out->y = v.y; return 1; }
