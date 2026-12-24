struct Rect;
struct T {
    float a, b, c, d;
};

extern "C" void FadeRect_SetRect(void *dArg, const Rect *rect)
{
    T *d = (T *)dArg;
    const T *s = (const T *)rect;
    *d = *s;
}
