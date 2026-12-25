struct BgField;

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct P {
    int x, y;
};

struct A {
    P v[70];
};

struct E {
    int a, b, c;
    float d, e;
    char p14[0xC];
    float f, g, h;
    char p2C[4];
    A q;

    E(const E &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), q(o.q) {}
};

struct F {};
struct V;
extern "C" void BgAnimPartList_InsertGrow(V *, E *, const E &, const F &, unsigned, bool);

struct V {
    E *start, *finish, *eos;

    void push_back(const E &x)
    {
        if (finish != eos) {
            new (finish) E(x);
            ++finish;
        } else {
            BgAnimPartList_InsertGrow(this, finish, x, F(), 1, true);
        }
    }
};

struct O {
    char p[0x15C];
    V v;
};

extern "C" int BgField_HasAnimPart(O *, const E &);

extern "C" void BgField_AddAnimPart(BgField *bgField, const E &x)
{
    O *o = (O *)bgField;
    if (!BgField_HasAnimPart(o, x))
        o->v.push_back(x);
}
