struct T {
    int a; int b; int c; int d; int e; int f; unsigned char g;
    bool operator==(const T &o) const { return a == o.a && b == o.b && c == o.c && d == o.d && g == o.g && e == o.e && f == o.f; }
    bool operator!=(const T &o) const { return !(*this == o); }
};
struct O { char p[0x14]; T cur; };
extern "C" void ItemMenu_SetParam(O *o, const T *v)
{
    if (*v != o->cur) {
        T *c = &o->cur;
        *c = *v;
    }
}
