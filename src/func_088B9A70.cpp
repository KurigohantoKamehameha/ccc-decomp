struct M { char p[0x1C]; int *f1C; };
struct S { M *mob; };
extern "C" M *Mob_Create(int, void *, int, int, int);
struct H { S *s; int v; H(S *a, int b) { v = b; s = a; } };
extern "C" bool func_088B9A70(S *s, void *name, int v)
{
    int g = v; void *n = name; if (n) { H h(s, g); M *m = Mob_Create(1, n, -1, 0, 0); s = h.s; g = h.v; if (m) { s->mob = m; *m->f1C = g; return 1; } } return 0;
}
