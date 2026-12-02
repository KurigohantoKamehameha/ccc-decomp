/* 0x08827E98 — matches SNC 1.2.7503.0 -O2 CPP. */
struct P { char pad[8]; short h; char p2[(0x5c - 8) - 4]; int w; };
struct S { char pad[0x1B8C]; struct P *p; };
extern "C" int func_08826A4C(struct S *);
extern "C" int func_08827E98(struct S *s){ int r = -1; if (s->p) { switch (func_08826A4C(s)) { case 1: r = s->p->w; break; case 2: r = s->p->h; break; } } return r; }

