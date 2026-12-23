struct E { void *a; void *b; void *c; char p[0x170 - 12]; };
struct O { struct E *e; int n; };
void Effect_Update(struct E *, float);
void EffectList_Update(struct O *o, float t){ int i; if (!o->e) return; for (i = 0; i < o->n; i++) { struct E *e = &o->e[i]; int ok = e ? (e->a && e->b && e->c) : 0; if (ok) Effect_Update(e, t); } }
