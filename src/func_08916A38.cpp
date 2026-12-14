template<class T> struct R { T *p; R(T *q) : p(q) {} };
struct I { int v; I(int x) : v(x) {} };
struct S { int f0; int f4; void *f8; char pc[0xC]; int f18; };
extern "C" void *Heap_Get(int id);
extern "C" void *Heap_New(void *, int, int, int, const char *, int);
extern "C" float sceDisplayGetFramePerSec(void);
extern "C" char D_08A1D2C8[];
extern "C" int D_08ADFD54;
extern "C" int func_08916A38(S *s, int a, int b, int n)
{
    I hn(n);
    R<S> hs(s);
    void *buf;
    s->f0 = a;
    s->f4 = b;
    s->f8 = 0;
    buf = Heap_New(Heap_Get(3), hn.v * 4, 2, 0x10, D_08A1D2C8, 0x9D);
    s = hs.p;
    s->f8 = buf;
    n = hn.v;
    if (buf == 0) return -1;
    s->f18 = n;
    D_08ADFD54 = (int)(90000.0f / sceDisplayGetFramePerSec() * 2.0f);
    return 0;
}
