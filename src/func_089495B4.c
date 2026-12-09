struct X { int a; };
struct O { char p[0x1A4]; struct X *f1A4; int f1A8; };
float func_089441B8(struct O *); void func_08948578(struct X *, float, int);
void func_089495B4(struct O *o){ struct X *p = o->f1A4; if (p) { int b = o->f1A8; func_08948578(p, func_089441B8(o), b); } }
