/* 0x08827898 — matches SNC 1.2.7503.0 -O2 CPP. */
struct P { char p0[32]; short a; char p1[14]; short b; };
struct S { char pad[0x1B8C]; struct P *p; };
extern "C" int func_08826A4C(struct S *);
extern "C" short func_08827898(struct S *s){ short r = 0; if (s->p) { switch (func_08826A4C(s)) { case 1: r = s->p->b; break; case 2: r = s->p->a; break; } } return r; }
