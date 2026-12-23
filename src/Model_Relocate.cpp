#define Rel(v, a) ((v) ? (v) + (int)(a) : 0)
struct C3 { int p[2]; int f8; };
struct B3 { int n; int p[2]; int fC, f10; };
struct A3 { int p[2]; int n; int fC; };
struct G3 { char p[32]; int n; int f24; int f28; char q[12]; };
struct Ent { char p[164]; int fA4; int fA8; char q[48]; int fDC; char r[4]; int fE4; char s[8]; };
struct Tex { char p[48]; };
struct Hdr { int n0; int ents; int n8; int texs; int f10; int f14; int n18; int f1C; char p[40]; int f48; int f4C; };
struct S { int f0; Hdr *h; };
struct Hit { Ent *e; int id; };
struct HS { int cnt; Hit h[256]; };
extern "C" { void TexData_Relocate(Tex *); void Model_RelocateMorph(S *); int Model_FindChildBones(S *, Ent *, Hit *, int *); }
extern "C" void Model_Relocate(S *s)
{
    if (s->h->f48 & 2) return;
    s->h->f14 = Rel(s->h->f14, &s->h->f14);
    s->h->ents = Rel(s->h->ents, &s->h->ents);
    s->h->texs = Rel(s->h->texs, &s->h->texs);
    { Ent *e = (Ent *)s->h->ents;
    for (int i = 0; i < s->h->n0; i++, e++) {
        if (e->fDC & 2) e->fA8 = Rel(e->fA8, &e->fA8);
    }
    }
    Tex *t = (Tex *)s->h->texs;
    for (int i = 0; i < s->h->n8; i++) TexData_Relocate(&t[i]);
    s->h->f1C = Rel(s->h->f1C, &s->h->f1C);
    G3 *g = (G3 *)s->h->f1C;
    for (int i = 0; i < s->h->n18; i++) {
        g[i].f28 = Rel(g[i].f28, &g[i].f28);
        A3 *a = (A3 *)g[i].f28;
        for (int j = 0; j < g[i].n; j++) {
            a[j].fC = Rel(a[j].fC, &a[j].fC);
            B3 *b = (B3 *)a[j].fC;
            for (int k = 0; k < a[j].n; k++) {
                b[k].fC = Rel(b[k].fC, &b[k].fC);
                b[k].f10 = Rel(b[k].f10, &b[k].f10);
                C3 *c = (C3 *)b[k].f10;
                for (int m = 0; m < b[k].n; m++) c[m].f8 = Rel(c[m].f8, &c[m].f8);
            }
        }
    }
    if (s->h->f48 & 1) {
        s->h->f4C = Rel(s->h->f4C, &s->h->f4C);
        Model_RelocateMorph(s);
    }
    { Ent *e = (Ent *)s->h->ents;
    for (int i = 0; i < s->h->n0; i++, e++) e->fE4 = -1; }
    Ent *e;
    HS q;
    q.cnt = 0;
    for (int i = 0; i < 256; i++) { q.h[i].e = 0; q.h[i].id = -1; }
    e = (Ent *)s->h->ents;
    for (int i = 0; i < s->h->n0; i++, e++) {
        if (Model_FindChildBones(s, e, q.h, &q.cnt) == 1) {
            if (i != q.h[0].id) e->fA4 = q.h[0].id;
            for (int j = 0; j < q.cnt - 1; j++) q.h[j].e->fE4 = q.h[j + 1].id;
        }
    }
    s->h->f48 |= 2;
}
