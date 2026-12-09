extern "C" void *Mem_New(int);
inline void *operator new(unsigned n) { return Mem_New(n); }
struct V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} } __attribute__((aligned(16)));
struct T { V e[32]; int f200, f204, f208; float f20C; int f210; T() {} };
extern "C" void func_088F8DE0(T *, V *);
extern "C" T *func_088F8D08(float a, T *t, V *src, int c, int d){ int i; if (!t) t = new T; for (i = 0; i < 32; i++) t->e[i] = *src; t->f204 = c; t->f208 = d; t->f20C = a; t->f200 = 0; t->f210 = 0; func_088F8DE0(t, src); return t; }
