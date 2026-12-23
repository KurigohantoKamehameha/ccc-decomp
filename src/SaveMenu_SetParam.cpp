struct T {
    int a; int b; unsigned char c; unsigned char d;
    bool operator==(const T &o) const { return a == o.a && b == o.b && c == o.c && d == o.d; }
    bool operator!=(const T &o) const { return !(*this == o); }
};
struct O { char p[0x14]; T cur; };
extern "C" void SaveMenu_SetParam(O *o, const T *v)
{
    if (*v != o->cur) {
        T *c = &o->cur;
        *c = *v;
    }
}
