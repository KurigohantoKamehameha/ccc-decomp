/* 0x08957A18 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" void *func_088E1918(int); extern "C" void func_0890E7CC(void *, void *);
template<class T> struct R { T *p; R(T *q) : p(q) {} };
struct P { int x; static void operator delete(void *p){ func_0890E7CC(func_088E1918(3), p); } };
struct P2 { int x; static void operator delete(void *p); };
inline void P2::operator delete(void *p){ func_0890E7CC(func_088E1918(3), p); }
extern "C" char D_08A2D4E0[1];
struct T { void *vt; static void operator delete(void *p){ func_0890E7CC(func_088E1918(3), p); } };
extern "C" void func_08957A18(T *t, int f){ if (t) { t->vt = D_08A2D4E0; if (f & 1) { R<T> r(t); func_0890E7CC(func_088E1918(3), r.p); } } }

