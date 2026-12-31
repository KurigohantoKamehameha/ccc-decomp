#include "game/ref.h"
#include "game/bg_sound_bank_list_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

struct U {};

struct F {
    char c;

    F() : c(0) {}
};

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
    REF(E) start;
    REF(E) finish;
    REF(E) eos;

    unsigned size() const { return finish - start; }

    unsigned capacity() const { return eos - start; }

    E *NewCopy(unsigned n, E *a, E *b)
    {
        E *r = Get(n);
        Copy0(a, b, r);
        return r;
    }
};

void BgSoundBankList_Reserve(void *list, unsigned int count)
{
    if (((V *)list)->capacity() < count) {
        const unsigned oldSize = ((V *)list)->size();
        E *newStart;
        if (((V *)list)->start) {
            newStart = ((V *)list)->NewCopy(count, ((V *)list)->start, ((V *)list)->finish);
            if (((V *)list)->start)
                Mem_Free(((V *)list)->start);
        } else
            newStart = Get(count);
        ((V *)list)->start = newStart;
        ((V *)list)->finish = newStart + oldSize;
        ((V *)list)->eos = newStart + count;
    }
}

int BgSoundBankList_GetCopyTag(void)
{
    volatile char tag;
    tag = 0;
    return tag;
}
