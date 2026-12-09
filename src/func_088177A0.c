struct X { int f0; int p; int f8; };
struct Q { int a; int f4; };
struct R { int a, b; struct Q *f8; };
struct O { char p[0x14]; int f14; char q[0x8DC - 0x18]; struct R *f8DC; };
struct X *func_0881E868(int); void func_0884BA10(int); void func_088F80EC(int);
void func_088177A0(struct O *o){ struct X *x; if (!o) return; x = func_0881E868(o->f14); if (x && (x->f8 & 0x200)) func_0884BA10(x->f0); { int *q = &o->f8DC->f8->f4; func_088F80EC(*q); } { int *q = &o->f8DC->f8->f4; *q = 0; } }
