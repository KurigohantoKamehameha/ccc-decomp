/* 0x088074F0 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" void *func_088E1918(int);
extern "C" void *func_0890E7A8(void *, int, int, unsigned, const char *, int);
extern "C" char D_089A7B00[1];
extern "C" void func_08957338(void *);
inline void *operator new(unsigned, void *p){ return p; }
struct A { A(){ func_08957338(this); } int x[4]; };
struct R { A *p; R(A *q) : p(q) {} };
extern "C" A *func_088074F0(void){  A *z = 0; R r(z); void *m = func_0890E7A8(func_088E1918(3), 4, 2, 0x10, D_089A7B00, 0x9E); A *res = r.p; if (m) res = new (m) A; return res; }
