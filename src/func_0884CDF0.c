struct Sub { int a; int f4; };
struct O { char p[0xC0]; int fC0; char q[0xF4 - 0xC4]; struct Sub fF4; };
int func_088423E0(int); void func_0884DF74(struct O *);
int func_0884CDF0(struct O *o){ struct Sub *s = &o->fF4; int r = 0; if (func_088423E0(s->f4)) { r = 1; func_0884DF74(o); o->fC0 = 1; } return r; }
