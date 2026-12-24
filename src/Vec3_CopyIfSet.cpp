struct T {
    float a, b, c;
    int d;
};

extern "C" void *Vec3_CopyIfSet(void *d, const void *s)
{
    if ((const T *)s)
        *((T *)d) = *((const T *)s);
    return ((T *)d);
}
