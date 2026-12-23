struct E { unsigned int flags; char p[0x1DC]; };
struct O { char p[0x84]; int n; struct E *e; };
int Layout_DrawFrame(struct O *, float, float, struct E *, int, int);
void Mob_DrawParts(struct O *o, float x, float y, int c, int d){ int i; for (i = 0; i < o->n; i++) { struct E *e = &o->e[i]; if ((e->flags & 1) && Layout_DrawFrame(o, x, y, e, c, d) == 2) return; } }
