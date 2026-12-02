/* 0x08910808 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S { char pad[0x34]; void *f34; int f38; };
extern "C" void func_0890D8AC(void *); extern "C" void func_0897AC98(void *);
template<class T> struct R { T *p; R(T *q) : p(q) {} };
extern "C" void func_08910808(S *s){ if (!s->f38) { R<S> r(s); func_0890D8AC(r.p->f34); func_0897AC98(r.p->f34); } }
