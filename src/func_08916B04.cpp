extern "C" void *Heap_Get(int);
extern "C" void Heap_Free(void *, void *);
template<class T> struct R { T *p; R(T *q) : p(q) {} };

struct O { int a, b; void *buf; };
extern "C" int func_08916B04(O *o)
{
    if (o->buf) {
        R<O> r(o);
        Heap_Free(Heap_Get(3), r.p->buf);
        r.p->buf = 0;
    }
    return 0;
}
