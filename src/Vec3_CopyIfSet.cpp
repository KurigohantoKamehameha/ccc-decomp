struct T {
    float a, b, c;
    int d;
};

extern "C" struct T *Vec3_CopyIfSet(struct T *d, const struct T *s)
{
    if (s)
        *d = *s;
    return d;
}
