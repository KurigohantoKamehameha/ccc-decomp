/* 0x08827128 — matches SNC 1.2.7503.0 -O2 CPP. */
struct P { char pad[0x12]; short h; char p[(0x50 - 0x16) - 8]; int w50; int w54; };
struct S { char pad[0x1B8C]; struct P *p; };
extern "C" int func_08826A4C(struct S *);
extern "C" int func_08827128(struct S *s){ int r = -1; if (s->p) { switch (func_08826A4C(s)) { case 0: r = s->p->h; break; case 1: r = s->p->w54; break; case 2: r = s->p->w54; break; } } return r; }

