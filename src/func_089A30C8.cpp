struct T {
    int a; int b; int c; int d; int e; unsigned char f; unsigned char g; unsigned char h; unsigned char i;
    bool operator==(const T &o) const { return a == o.a && b == o.b && c == o.c && d == o.d && e == o.e && f == o.f && g == o.g && h == o.h && i == o.i; }
    bool operator!=(const T &o) const { return !(*this == o); }
};
struct O { char p[0x14]; T cur; };
extern "C" void func_089A30C8(O *o, const T *v)
{
    if (*v != o->cur) {
        T *c = &o->cur;
        *c = *v;
    }
}
