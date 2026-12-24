struct T {
    float a, b, c, d;
};

extern "C" void FadeRect_SetRect(struct T *d, const struct T *s)
{
    *d = *s;
}
