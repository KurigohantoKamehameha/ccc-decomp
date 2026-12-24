struct OsiokiProperty;
struct OsiokiValue;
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

extern "C" void Osioki_SetParam(OsiokiProperty *osiokiProperty, const OsiokiValue *osiokiValue)
{
    if (*((const Msg *)osiokiValue) != ((S *)osiokiProperty)->m)
        ((S *)osiokiProperty)->m = *((const Msg *)osiokiValue);
}
