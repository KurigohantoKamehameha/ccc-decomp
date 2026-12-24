#include "game/battle_movement.h"

extern "C" void *Mem_New(unsigned int);
extern "C" void Mem_Free(void *);

inline void *operator new(unsigned, void *p)
{
    return p;
}

struct T {
    int a, b, c;
    float d, e;
    UnitPosition v;

    T(const T &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), v(o.v) {}
};

struct Tag {};

inline T *UCopy(T *first, T *last, T *out, const Tag &)
{
    T *cur = out;
    for (; first != last; ++first, ++cur)
        new (cur) T(*first);
    return cur;
}

inline void Destroy(T *p)
{
}

inline void DestroyRange(T *first, T *last, const Tag &)
{
    for (; first != last; ++first)
        Destroy(first);
}

inline T *Get(unsigned int n)
{
    return n ? (T *)Mem_New(n * sizeof(T)) : 0;
}

struct Vec {
    T *start, *finish, *eos;

    unsigned int size() const { return finish - start; }

    unsigned int capacity() const { return eos - start; }

    T *NewCopy(unsigned int n, T *first, T *last)
    {
        T *r = Get(n);
        UCopy(first, last, r, Tag());
        return r;
    }

    void Set(T *s, T *f, T *e)
    {
        start = s;
        finish = f;
        eos = e;
    }
};

extern "C" void BgPartList_Reserve(Vec *v, unsigned int n)
{
    if (v->capacity() < n) {
        const unsigned int old = v->size();
        T *t;
        if (v->start) {
            t = v->NewCopy(n, v->start, v->finish);
            T *first = v->start, *last = v->finish;
            DestroyRange(first, last, Tag());
            if (v->start)
                Mem_Free(v->start);
        } else
            t = Get(n);
        v->Set(t, t + old, t + n);
    }
}
