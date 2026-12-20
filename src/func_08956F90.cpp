extern "C" void *Heap_Get(int);
extern "C" void *Heap_NewTagged(void *, int, int, unsigned, const char *, int);
extern "C" char D_08A1FA58[1];
extern "C" void func_08957138(void *);
extern "C" void func_0895785C(void *);
extern "C" void func_08957A04(void *);
struct G { char p0[4]; unsigned int flags; char p8[0x2C - 8]; int f2C; };
extern "C" G g_GameState;
inline void *operator new(unsigned, void *p){ return p; }
struct A { A(){ func_08957138(this); } int x[1]; };
struct B { B(){ func_0895785C(this); } int x[1]; };
struct C { C(){ func_08957A04(this); } int x[1]; };
template<class T> struct R { T *p; R() {} };
template<class T> inline T *Make(R<T> &r)
{
    T *z = 0;
    r.p = z;
    void *m = Heap_NewTagged(Heap_Get(3), sizeof(T), 2, 16, D_08A1FA58, 0x9E);
    T *res = r.p;
    if (m) res = new (m) T;
    return res;
}
extern "C" void *func_08956F90(void)
{
    R<C> rc;
    R<B> rb;
    R<A> ra1;
    R<A> ra0;
    if (g_GameState.flags & 0x40000000) return Make(ra0);
    switch (g_GameState.f2C) {
    case 1: return Make(ra1);
    case 2: return Make(rb);
    default: return Make(rc);
    }
}
