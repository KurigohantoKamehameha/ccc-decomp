struct ShopParams;
struct T {
    int w[24];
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

extern "C" void Shop_SetParam(void *o, const ShopParams *shopParams)
{
    T *c = &((O *)o)->cur;
    if (Diff((const T *)shopParams, c))
        *c = *((const T *)shopParams);
}
