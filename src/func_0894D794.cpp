template<class T> struct V { T v; V(T x) : v(x) {} };
struct P { char p[0x23E]; short f23E; };
extern "C" P *func_0894D4FC(int); extern "C" int func_0894BEAC(P *, int); extern "C" void func_0894D620(P *);
extern "C" int func_0894D794(int k){ V<int> h(k); P *p = func_0894D4FC(h.v); int kk = h.v; if (p) { if (func_0894BEAC(p, kk)) return p->f23E; func_0894D620(p); } return -1; }
