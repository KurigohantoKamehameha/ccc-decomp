struct P { short h; };
struct S { char pad[0x1B8C]; struct P *p; };
extern "C" int func_08826A4C(struct S *);
extern "C" int func_08827694(struct S *s){ int r = -1; if (s->p) { switch (func_08826A4C(s)) { case 0: r = s->p->h; break; case 1: r = s->p->h; break; case 2: r = s->p->h; break; } } return r; }
