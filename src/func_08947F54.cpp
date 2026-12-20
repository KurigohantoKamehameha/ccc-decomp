extern "C" void *Heap_Get(int);
extern "C" void *Heap_NewTagged(void *, int, int, unsigned, const char *, int);
extern "C" void *Heap_New(void *, int, int, unsigned, const char *, int);
extern "C" char D_08A1F760[1];
extern "C" void func_0890AC1C(void *);
extern "C" void func_0890B068(void *);
extern "C" void func_088FB5A0(void *, void *);
inline void *operator new(unsigned, void *p){ return p; }
struct T { T(){ func_0890AC1C(this); } char p[0x1C]; int f1C; int f20; char q[0xC]; };
template<class X> struct R { X *p; R() {} R(X *q) : p(q) {} };
struct S { char p[4]; void *f4; char q[4]; T *fC; };
extern "C" bool func_08947F54(S *s, int id, int unused, int *out, bool hi)
{
    R<T> ra;
    R<T> rb;
    if (hi) {
        T *z = 0;
        rb.p = z;
        void *m = Heap_NewTagged(Heap_Get(3), 0x30, 0x25, 16, D_08A1F760, 0x9E);
        T *res = rb.p;
        if (m) res = new (m) T;
        s->fC = res;
    } else {
        T *z = 0;
        ra.p = z;
        void *m = Heap_New(Heap_Get(3), 0x30, 0x25, 16, D_08A1F760, 0x9D);
        T *res = ra.p;
        if (m) res = new (m) T;
        s->fC = res;
    }
    if (s->fC && id) {
        s->fC->f1C = id;
        func_0890B068(s->fC);
        s->fC->f20 = 1;
        func_088FB5A0(s->f4, s->fC);
        if (out) *out = s->fC->f20;
        return true;
    }
    return 0;
}
