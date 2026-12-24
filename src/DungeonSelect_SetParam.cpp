struct Msg {
    int a;
    int b;
    unsigned char c;
};

inline bool operator==(const Msg &x, const Msg &y)
{
    return x.a == y.a && x.b == y.b && x.c == y.c;
}

struct S {
    char pad[0x14];
    Msg m;
};

inline bool operator!=(const Msg &x, const Msg &y)
{
    return !(x == y);
}

extern "C" void DungeonSelect_SetParam(S *s, const Msg *m)
{
    if (*m != s->m)
        s->m = *m;
}
