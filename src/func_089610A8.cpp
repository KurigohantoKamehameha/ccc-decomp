inline void *operator new(unsigned int, void *p) { return p; }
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
extern "C" void func_089A5B20(V *, E *, const E &, const F &, unsigned, bool);
struct V {
    E *start, *finish, *eos;
    void push_back(const E &x)
    {
        if (finish != eos) {
            new (finish) E(x);
            ++finish;
        } else {
            func_089A5B20(this, finish, x, F(), 1, true);
        }
    }
};
struct O { char p[0x150]; V v; };
extern "C" int func_08960FF0(O *, const E &);
extern "C" void func_089610A8(O *o, const E &x)
{
    if (!func_08960FF0(o, x)) o->v.push_back(x);
}
