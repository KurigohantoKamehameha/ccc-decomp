struct T {
    int w[11];
};

struct O {
    char p[0x14];
    T cur;
};

inline bool Same(const T *a, const T *b)
{
    return a == b;
}

inline bool Diff(const T *a, const T *b)
{
    return !Same(a, b);
}

extern "C" void NameEntry_SetParam(O *o, const T *v)
{
    T *c = &o->cur;
    if (Diff(v, c))
        *c = *v;
}
