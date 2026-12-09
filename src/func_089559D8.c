struct E { void *a; void *b; void *c; char p[0x170 - 12]; };
struct O { struct E *e; int n; };
void func_08954798(struct E *, float);
void func_089559D8(struct O *o, float t){ int i; if (!o->e) return; for (i = 0; i < o->n; i++) { struct E *e = &o->e[i]; int ok = e ? (e->a && e->b && e->c) : 0; if (ok) func_08954798(e, t); } }
