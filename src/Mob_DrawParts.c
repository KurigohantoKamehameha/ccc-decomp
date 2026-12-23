#include "game/mob_layout.h"

struct E { unsigned int flags; char p[0x1DC]; };

int Layout_DrawFrame(struct MobLayout *, float, float, struct E *, int, int);
void Mob_DrawParts(struct MobLayout *o, float x, float y, int c, int d){ int i; for (i = 0; i < o->count; i++) { struct E *e = &((struct E *)o->parts)[i]; if ((e->flags & 1) && Layout_DrawFrame(o, x, y, e, c, d) == 2) return; } }
