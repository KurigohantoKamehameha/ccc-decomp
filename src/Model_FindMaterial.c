struct E { char name[0x30]; };
struct T { int a, b, n; struct E *e; };
struct O { int a; struct T *f4; };
int strcmp(const char *, const char *);
int Model_FindMaterial(struct O *o, const char *s){ int i, n; if (o->f4) { n = o->f4->n; for (i = 0; i < n; i++) { struct E *e = &o->f4->e[i]; if (e && strcmp(e->name, s) == 0) return i; } } return -1; }
