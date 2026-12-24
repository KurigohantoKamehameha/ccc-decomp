extern "C" void *Mem_New(unsigned int);
extern "C" void Mem_Free(void *);

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct E {
    int a, b, c;
    float d, e;
    char p14[0xC];
    float f, g, h;
    char p2C[4];

    E(const E &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h) {}
};

struct F {};

inline const unsigned &Max(const unsigned &a, const unsigned &b)
{
    return a < b ? b : a;
}

inline E *UCopy(E *first, E *last, E *out, const F &)
{
    E *cur = out;
    for (; first != last; ++first, ++cur)
        new (cur) E(*first);
    return cur;
}

inline E *UFill(E *first, unsigned n, const E &x, const F &)
{
    E *cur = first;
    for (; n > 0; --n, ++cur)
        new (cur) E(x);
    return cur;
}

inline void DAux(E *first, E *last, const F &)
{
    for (; first != last; ++first)
        ;
}

inline E *UC(E *first, E *last, E *out)
{
    return UCopy(first, last, out, F());
}

inline E *UN(E *first, unsigned n, const E &x)
{
    return UFill(first, n, x, F());
}

inline void De(E *first, E *last)
{
    DAux(first, last, F());
}

inline E *Get(unsigned n)
{
    return n ? (E *)Mem_New(n * sizeof(E)) : 0;
}

struct V {
    E *start, *finish, *eos;

    unsigned size() const { return finish - start; }

    void Clear()
    {
        DAux(start, finish, F());
        if (start)
            Mem_Free(start);
    }

    void Set(E *a, E *b, E *c)
    {
        start = a;
        finish = b;
        eos = c;
    }
};

extern "C" void BgPartList_InsertGrow(V *v, E *pos, const E &x, const F &, unsigned int n, bool atend)
{
    const unsigned old = v->size();
    const unsigned len = old + Max(old, n);
    E *ns = Get(len);
    E *nf = ns;
    nf = UC(v->start, pos, ns);
    if (n == 1) {
        new (nf) E(x);
        ++nf;
    } else
        nf = UN(nf, n, x);
    if (!atend)
        nf = UC(pos, v->finish, nf);
    E *e = v->finish, *s = v->start;
    De(s, e);
    if (s)
        Mem_Free(s);
    v->Set(ns, nf, ns + len);
}
