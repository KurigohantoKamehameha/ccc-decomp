extern "C" void *Mem_New(unsigned int);
extern "C" void Mem_Free(void *);
extern "C" void memmove(void *, const void *, int);

struct U {};

struct F {
    char c;

    F() : c(0) {}
};

extern "C" int BgSoundBankList_GetCopyTag();
typedef int E;

inline E *Copy2(E *first, E *last, E *out, const U &, const U &, const F &)
{
    if (last == first)
        return out;
    memmove(out, first, (char *)last - (char *)first);
    return out;
}

inline E *Copy1(E *first, E *last, E *out, const U &, const U &, const F &)
{
    U u, w;
    F f;
    int k = BgSoundBankList_GetCopyTag();
    const int *pk = &k;
    return Copy2(first, last, out, u, w, f);
}

inline E *Copy0(E *first, E *last, E *out)
{
    U u, w;
    F f;
    return Copy1(first, last, out, u, w, f);
}

inline E *Get(unsigned n)
{
    return n ? (E *)Mem_New(n * sizeof(E)) : 0;
}

struct V {
    E *start, *finish, *eos;

    unsigned size() const { return finish - start; }

    unsigned capacity() const { return eos - start; }

    E *NewCopy(unsigned n, E *a, E *b)
    {
        E *r = Get(n);
        Copy0(a, b, r);
        return r;
    }
};

extern "C" void BgSoundBankList_Reserve(V *v, unsigned n)
{
    if (v->capacity() < n) {
        const unsigned old = v->size();
        E *t;
        if (v->start) {
            t = v->NewCopy(n, v->start, v->finish);
            if (v->start)
                Mem_Free(v->start);
        } else
            t = Get(n);
        v->start = t;
        v->finish = t + old;
        v->eos = t + n;
    }
}
