extern "C" void *Heap_Get(int);
extern "C" void *Heap_NewTagged(void *, int, int, unsigned, const char *, int);
extern "C" char D_08A1FA90[1];
extern "C" int GameOver_GetResult(void);
extern "C" void func_08957A04(void *);
extern "C" void func_08956E5C(void *, int);
inline void *operator new(unsigned, void *p){ return p; }
struct A { A(){ func_08957A04(this); } int x[1]; };
struct B { B(int f){ func_08956E5C(this, f); } int x[2]; };
template<class T> struct R { T *p; R() {} R(T *q) : p(q) {} };
extern "C" void *func_0895726C(void)
{
    R<A> ra;
    R<B> rb;
    if (GameOver_GetResult() == 0) {
        B *z = 0;
        rb.p = z;
        void *m = Heap_NewTagged(Heap_Get(3), 8, 2, 16, D_08A1FA90, 0x9E);
        B *res = rb.p;
        if (m) res = new (m) B(0);
        return res;
    } else {
        A *z = 0;
        ra.p = z;
        void *m = Heap_NewTagged(Heap_Get(3), 4, 2, 16, D_08A1FA90, 0x9E);
        A *res = ra.p;
        if (m) res = new (m) A;
        return res;
    }
}
