struct T {
    float x, y;
    int a, b;
};

extern "C" void Gauge_SetPos(struct T *d, const struct T *s)
{
    *d = *s;
}
