struct K { float t; int a, b; };
struct A { char p[0x20]; int n; int q; struct K *k; char r[4]; };
struct B { char p[0x14]; struct A *a; };
struct O { struct B *b; };
void MaterialAnim_FindKey(struct O *o, int i, float t, struct K **out){ struct A *a = &o->b->a[i]; int j; struct K *k; if (!a) return; k = &a->k[a->n - 1]; j = a->n - 1; while (j >= 0) { if (k->t <= t) { *out = k; break; } j--; k--; } }
