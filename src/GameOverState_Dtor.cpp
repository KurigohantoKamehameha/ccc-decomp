extern "C" void *Heap_Get(int);
extern "C" void Heap_FreeOrFail(void *, void *);

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

struct P2 {
    int x;
    static void operator delete(void *p);
};

inline void P2::operator delete(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}

extern "C" char FlowState_vtable[1];

struct T {
    void *vt;

    static void operator delete(void *p) { Heap_FreeOrFail(Heap_Get(3), p); }
};

extern "C" void GameOverState_Dtor(void *tArg, int f)
{
    T *t = (T *)tArg;
    if (t) {
        t->vt = FlowState_vtable;
        if (f & 1) {
            R<T> r(t);
            Heap_FreeOrFail(Heap_Get(3), r.p);
        }
    }
}
