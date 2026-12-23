struct P1 {
    unsigned char a;
    bool operator==(const P1 &o) const { return a == o.a; }
    bool operator!=(const P1 &o) const { return !(*this == o); }
};
struct O { char p[0x14]; P1 cur; };
extern "C" void Progress_SetParam(O *o, const P1 *v)
{
    if (*v != o->cur) {
        P1 *c = &o->cur;
        signed char x = v->a;
        c->a = x;
    }
}
