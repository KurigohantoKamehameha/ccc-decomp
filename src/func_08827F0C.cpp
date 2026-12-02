/* 0x08827F0C — matches SNC 1.2.7503.0 -O2 CPP. */
struct P { char pad[0xa]; short h; char p2[(0x60 - 8) - 4]; int w; };
struct S { char pad[0x1B8C]; struct P *p; };
extern "C" int func_08826A4C(struct S *);
extern "C" int func_08827F0C(struct S *s){ int r = -1; if (s->p) { switch (func_08826A4C(s)) { case 1: r = s->p->w; break; case 2: r = s->p->h; break; } } return r; }

