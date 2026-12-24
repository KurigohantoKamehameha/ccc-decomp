struct R8 {
    int w[8];
};

extern "C" int AnimArc_ReadHeader(const R8 *s, R8 *d)
{
    if (s) {
        *d = *s;
        return 1;
    }
    return 0;
}
