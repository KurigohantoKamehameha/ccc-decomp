struct E { char name[0x30]; };
struct T { int a, b, n; struct E *e; };
struct O { int a; struct T *f4; };
char *strstr(const char *, const char *);
int Model_FindMaterialLike(struct O *o, const char *s){ int i, n; if (o->f4) { n = o->f4->n; for (i = 0; i < n; i++) { struct E *e = &o->f4->e[i]; if (e && strstr(e->name, s)) return i; } } return -1; }
