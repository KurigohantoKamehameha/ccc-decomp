struct E { char name[0x30]; };
struct K { char p[0x2C]; int f2C; char q[0x3C - 0x30]; };
struct T { int a, b; int n; struct E *e; int nk; struct K *k; };
struct F4 { int a; unsigned int f4; char p[8]; };
struct Q { char p[0x14]; void *f14; };
struct O { int a; struct T *f4; char p[0x140 - 8]; char *f140; char q[0x210 - 0x144]; struct F4 *f210; };
char *strstr(const char *, const char *); void func_088F10E0(void *, void *);
void func_088FDB20(struct O *o, char *s, struct Q *q){ int i, j; if (o->f4 && s && q) { for (i = 0; i < o->f4->n; i++) { if (strstr(o->f4->e[i].name, s)) { func_088F10E0(o->f140 + i * 0x18, q->f14); for (j = 0; j < o->f4->nk; j++) { if (o->f4->k[j].f2C == i) o->f210[j].f4 |= 4; } } } } }
