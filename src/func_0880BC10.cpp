struct P { int f0, f4, f8; };
struct O { char p[0x1BE4]; P *a[8]; };
extern "C" void func_08954C00(P *);
inline bool Ready(P *p) { return p->f0 && p->f4 && p->f8; }
extern "C" void func_0880BC10(O *o){ for (int i = 0; i < 8; i++) { if (o->a[i]) { if (Ready(o->a[i])) func_08954C00(o->a[i]); o->a[i] = 0; } } }
