struct T {
    int a; int b; int c; unsigned char d; unsigned char e;
    bool operator==(const T &o) const { return a == o.a && b == o.b && c == o.c && d == o.d && e == o.e; }
    bool operator!=(const T &o) const { return !(*this == o); }
};
struct O { char p[0x14]; T cur; };
extern "C" void InfoMatrix_SetParam(O *o, const T *v)
{
    if (*v != o->cur) {
        T *c = &o->cur;
        *c = *v;
    }
}
