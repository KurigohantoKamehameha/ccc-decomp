struct Sync { int flag; void *buf; };
template<class T> struct R { T *p; R(T *q) : p(q) {} };
extern "C" void func_08918B5C(void *p);
extern "C" void *Heap_Get(int id);
extern "C" void Heap_Free(void *heap, void *p);
extern "C" int sceKernelDeleteEventFlag(int id);
extern "C" int func_08916D8C(Sync *s)
{
    int r = 0;
    void *buf = s->buf;
    if (buf != 0) {
        R<Sync> h(s);
        func_08918B5C(buf);
        Heap_Free(Heap_Get(3), h.p->buf);
        s = h.p;
        s->buf = 0;
    }
    sceKernelDeleteEventFlag(s->flag);
    return r;
}
