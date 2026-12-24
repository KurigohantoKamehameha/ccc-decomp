struct BarData;
struct V {
    int a, b, c, d;
    float e, f, g, h, i, j;
    int k, l, m, n, o, p;
};

extern "C" void ScrollBarState_Assign(BarData *d, const BarData *s)
{
    *((V *)d) = *((const V *)s);
}
