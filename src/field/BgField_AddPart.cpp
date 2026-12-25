struct BgField;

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
struct V;
extern "C" void BgPartList_InsertGrow(V *, E *, const E &, const F &, unsigned, bool);

struct V {
    E *start, *finish, *eos;

    void push_back(const E &x)
    {
        if (finish != eos) {
            new (finish) E(x);
            ++finish;
        } else {
            BgPartList_InsertGrow(this, finish, x, F(), 1, true);
        }
    }
};

struct O {
    char p[0x150];
    V v;
};

extern "C" int BgField_HasPart(O *, const E &);

extern "C" void BgField_AddPart(BgField *bgField, const E &x)
{
    O *o = (O *)bgField;
    if (!BgField_HasPart(o, x))
        o->v.push_back(x);
}
