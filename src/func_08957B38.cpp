/* 0x08957B38 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" void *func_088E1918(int);
extern "C" void *func_0890E7A8(void *, int, int, unsigned, const char *, int);
extern "C" char D_08A1FB10[1];
extern "C" void func_08956E5C(void *, int);
inline void *operator new(unsigned, void *p){ return p; }
struct A { A(){ func_08956E5C(this, 0); } int x[4]; };
struct R { A *p; R(A *q) : p(q) {} };
extern "C" A *func_08957B38(void){  A *z = 0; R r(z); void *m = func_0890E7A8(func_088E1918(3), 8, 2, 0x10, D_08A1FB10, 0x9E); A *res = r.p; if (m) res = new (m) A; return res; }
