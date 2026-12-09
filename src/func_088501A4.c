struct X { int a; int f4; };
struct Y { char p[0x18]; int f18; };
struct Sub { int a; struct Y *f4; };
struct O { char p[0xF4]; struct Sub fF4; };
struct X *func_0882397C(int);
int func_088501A4(struct O *o){ struct Sub *s = &o->fF4; struct X *x; if (!s->f4) return 0; x = func_0882397C(s->f4->f18); if (!x) return 0; if (x->f4 & 1) return 1; return 0; }
