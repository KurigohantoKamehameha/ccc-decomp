extern "C" void *Mem_New(int);
inline void *operator new(unsigned n) { return Mem_New(n); }
struct X { int a[4]; X(); };
struct O { char p[0x10]; X *f10; };
extern "C" int func_0883DB38(X *, int, float); extern "C" int func_0883DBAC(X *, int); extern "C" void func_08841408(O *);
extern "C" int func_088411DC(O *o, int a, int b){ if (!a || !b) return 0; o->f10 = new X; if (!o->f10) return 0; if (!func_0883DB38(o->f10, a, 0.01f)) { func_08841408(o); return 0; } if (!func_0883DBAC(o->f10, b)) { func_08841408(o); return 0; } return 1; }
