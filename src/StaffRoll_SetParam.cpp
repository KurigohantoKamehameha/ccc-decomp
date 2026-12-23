struct P2 {
    unsigned char a, b;
    bool operator==(const P2 &o) const { return b == o.b && a == o.a; }
    bool operator!=(const P2 &o) const { return !(*this == o); }
};
struct O { char p[0x14]; P2 cur; };
extern "C" void StaffRoll_SetParam(O *o, const P2 *v)
{
    if (*v != o->cur) {
        P2 *c = &o->cur;
        signed char x = v->a;
        signed char y = v->b;
        c->a = x;
        c->b = y;
    }
}
