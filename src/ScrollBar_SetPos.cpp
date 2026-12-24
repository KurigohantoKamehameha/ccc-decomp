struct T {
    float x, y;
    int a, b;
};

extern "C" void ScrollBar_SetPos(void *dArg, const void *sArg)
{
    T *d = (T *)dArg;
    const T *s = (const T *)sArg;
    *d = *s;
}
