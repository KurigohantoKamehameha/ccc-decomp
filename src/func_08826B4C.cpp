/* 0x08826B4C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct P { char pad[0x14]; short h; char p[0x50 - 0x16]; int w50; int w54; };
struct S { char pad[0x1B8C]; struct P *p; };
extern "C" int func_08826A4C(struct S *);
extern "C" int func_08826B4C(struct S *s){ int r = -1; if (s->p) { switch (func_08826A4C(s)) { case 1: r = s->p->w50; break; case 2: r = s->p->w50; break; } } return r; }
