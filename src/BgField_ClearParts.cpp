#include "game/vec.h"

extern "C" {
void *Model_Ctor(void *);
void Model_Unload(void *);
void Model_Dtor(void *, int);
}

struct E1 {
    int a, b, c;
    float d, e;
    int p14[3];
    Vec3WA pos;
};

struct P2 {
    int x, y;
};

struct E2 {
    P2 v[76];
};

struct TagA {};

struct TagB {};

struct TagC {};

template <class T> inline T *Cpy2(T *f, T *l, T *o, const TagA &, const TagB &)
{
    for (int n = l - f; n > 0; --n) {
        *o = *f;
        ++f;
        ++o;
    }
    return o;
}

template <class T> inline T *Cpy(T *f, T *l, T *o)
{
    return Cpy2(f, l, o, TagA(), TagB());
}

inline void Des(E1 *)
{
}

inline void Des(E2 *p)
{
    if (p) {
        Model_Unload(&p->v[6]);
        Model_Dtor(&p->v[6], 2);
    }
}

template <class T> inline void Des2(T *f, T *l, const TagC &)
{
    for (; f != l; ++f)
        Des(f);
}

template <class T> struct Vec {
    T *s, *f, *e;

    unsigned int size() const { return f - s; }

    T *erase(T *a, T *b)
    {
        T *i = Cpy2(b, f, a, TagA(), TagB());
        Des2(i, f, TagC());
        f = i;
        return a;
    }

    void clear()
    {
        T *l = f;
        T *i = Cpy2(l, l, s, TagA(), TagB());
        T *z = f;
        Des2(i, z, TagC());
        f = i;
    }
};

struct Fld {
    char p[0x150];
    Vec<E1> v1;
    Vec<E2> v2;
};

extern "C" E2 *BgField_AnimPartsBegin(Fld *);
extern "C" E2 *BgField_AnimPartsEnd(Fld *);

extern "C" void BgField_ClearParts(Fld *bgField)
{
    if (bgField->v1.size())
        bgField->v1.clear();
    if (bgField->v2.size()) {
        E2 *it = BgField_AnimPartsBegin(bgField);
        E2 *end = BgField_AnimPartsEnd(bgField);
        for (; it != end; ++it)
            Model_Unload(&it->v[6]);
        bgField->v2.clear();
    }
}
