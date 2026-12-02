/* 0x0896C250 — matches SNC 1.2.7503.0 -O2 CPP.
 * Debug-pool new of a 16-byte object. The null result is held in a 4-byte class built from a
 * pointer variable, which SNC keeps on the stack (the original's "spill" pattern). */
extern "C" void *func_088E1918(int);
extern "C" void *func_0890E7A8(void *, int, int, unsigned, const char *, int);
extern "C" char D_08A21124[1];
extern "C" void func_08957A04(void *);
inline void *operator new(unsigned, void *p){ return p; }
struct A { A(){ func_08957A04(this); } int x[4]; };
struct P { A *p; };
struct Q { A *p; Q() : p(0) {} };
struct R { A *p; R(A *q) : p(q) {} };
extern "C" A *func_0896C250(void){ A *z = 0; R r(z); void *m = func_0890E7A8(func_088E1918(3), 4, 2, 16, D_08A21124, 0x9E); A *res = r.p; if (m) res = new (m) A; return res; }
