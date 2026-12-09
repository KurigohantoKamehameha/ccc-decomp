extern "C" void *Mem_New(int);
inline void *operator new(unsigned n) { return Mem_New(n); }
inline void *operator new(unsigned, void *p) { return p; }
struct X { char d[400]; X(); };
struct O { char p[0x14]; int f14; char q[0x3F0 - 0x18]; char f3F0[0x8CC - 0x3F0]; X *f8CC; char r[0x1BE2 - 0x8D0]; unsigned char f1BE2; };
extern "C" int func_08821DB8(int); extern "C" int func_08821DD8(int); extern "C" int func_08821E1C(int); extern "C" int func_088FCAD0(void *, int); extern "C" void *func_088FC894(void *, int); extern "C" void *func_088E1A24(int, int); extern "C" void func_08810474(X *, void *, void *, void *);
extern "C" void func_0881FCBC(O *o){ if (func_08821DB8(o->f14) || func_08821DD8(o->f14) || func_08821E1C(o->f14)) { void *base = o->f3F0; void *a = func_088FC894(base, func_088FCAD0(base, 4)); void *b = func_088FC894(base, func_088FCAD0(base, 2)); void *c = func_088FC894(base, func_088FCAD0(base, 3)); if (a && b && c) { X *x; if (o->f1BE2) { x = new (func_088E1A24(400, 1)) X; o->f8CC = x; } else { x = new X; o->f8CC = x; } if (x) func_08810474(x, a, b, c); } } }
