struct E { void *a; void *b; void *c; char p[0x90 - 12]; unsigned short f90lo : 14; unsigned short hide : 1; unsigned short off : 1; char q[0x170 - 0x92]; };
struct O { struct E *e; int n; };
void Effect_Draw(struct E *);

void EffectList_DrawFront(struct O *o){ int i; if (!o->e) return; for (i = 0; i < o->n; i++) { struct E *e = &o->e[i]; int ok = e ? (e->a && e->b && e->c) : 0; if (ok) { int h = e->hide; if (h == 0) Effect_Draw(e); } } }
