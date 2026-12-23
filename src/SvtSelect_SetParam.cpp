struct T {
    int a;
    unsigned char b;
    bool operator==(const T &o) const { return a == o.a && b == o.b; }
    bool operator!=(const T &o) const { return !(*this == o); }
};
struct O { char p[0x14]; T cur; };
extern "C" void SvtSelect_SetParam(O *o, const T *v)
{
    if (*v != o->cur) {
        T *c = &o->cur;
        *c = *v;
    }
}
