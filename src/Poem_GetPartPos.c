#include "game/vec.h"

struct O { char p[0xB0]; char fB0[0x60]; };
int Layout_FindPart(void *, int); void Layout_GetPartPos(void *, int, struct Vec2W *);
void Poem_GetPartPos(struct Vec2W *out, struct O *o, int name){ struct Vec2W q; void *l; q.x = 0.0f; q.y = 0.0f; l = o->fB0; Layout_GetPartPos(l, Layout_FindPart(l, name), &q); *out = q; }
