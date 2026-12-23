#include "game/model.h"

#define Rel(v, a) ((v) ? (v) + (int)(a) : 0)
struct C3 { int p[2]; int f8; };
struct B3 { int n; int p[2]; int fC, f10; };
struct A3 { int p[2]; int n; int fC; };
struct G3 { char p[32]; int n; int f24; int f28; char q[12]; };
struct Ent { char p[164]; int fA4; int fA8; char q[48]; int fDC; char r[4]; int fE4; char s[8]; };
struct Tex { char p[48]; };
struct Hdr { int n0; int ents; int n8; int texs; int f10; int f14; int n18; int f1C; char p[40]; int f48; int f4C; };

struct Hit { Ent *e; int id; };
struct HS { int cnt; Hit h[256]; };
extern "C" { void TexData_Relocate(Tex *); void Model_RelocateMorph(Model *); int Model_FindChildBones(Model *, Ent *, Hit *, int *); }
extern "C" void Model_Relocate(Model *s)
{
    if (((Hdr *)s->data)->f48 & 2) return;
    ((Hdr *)s->data)->f14 = Rel(((Hdr *)s->data)->f14, &((Hdr *)s->data)->f14);
    ((Hdr *)s->data)->ents = Rel(((Hdr *)s->data)->ents, &((Hdr *)s->data)->ents);
    ((Hdr *)s->data)->texs = Rel(((Hdr *)s->data)->texs, &((Hdr *)s->data)->texs);
    { Ent *e = (Ent *)((Hdr *)s->data)->ents;
    for (int i = 0; i < ((Hdr *)s->data)->n0; i++, e++) {
        if (e->fDC & 2) e->fA8 = Rel(e->fA8, &e->fA8);
    }
    }
    Tex *t = (Tex *)((Hdr *)s->data)->texs;
    for (int i = 0; i < ((Hdr *)s->data)->n8; i++) TexData_Relocate(&t[i]);
    ((Hdr *)s->data)->f1C = Rel(((Hdr *)s->data)->f1C, &((Hdr *)s->data)->f1C);
    G3 *g = (G3 *)((Hdr *)s->data)->f1C;
    for (int i = 0; i < ((Hdr *)s->data)->n18; i++) {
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
    if (((Hdr *)s->data)->f48 & 1) {
        ((Hdr *)s->data)->f4C = Rel(((Hdr *)s->data)->f4C, &((Hdr *)s->data)->f4C);
        Model_RelocateMorph(s);
    }
    { Ent *e = (Ent *)((Hdr *)s->data)->ents;
    for (int i = 0; i < ((Hdr *)s->data)->n0; i++, e++) e->fE4 = -1; }
    Ent *e;
    HS q;
    q.cnt = 0;
    for (int i = 0; i < 256; i++) { q.h[i].e = 0; q.h[i].id = -1; }
    e = (Ent *)((Hdr *)s->data)->ents;
    for (int i = 0; i < ((Hdr *)s->data)->n0; i++, e++) {
        if (Model_FindChildBones(s, e, q.h, &q.cnt) == 1) {
            if (i != q.h[0].id) e->fA4 = q.h[0].id;
            for (int j = 0; j < q.cnt - 1; j++) q.h[j].e->fE4 = q.h[j + 1].id;
        }
    }
    ((Hdr *)s->data)->f48 |= 2;
}
