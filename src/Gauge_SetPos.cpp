struct Gauge;
struct Pos2W;
struct T {
    float x, y;
    int a, b;
};

extern "C" void Gauge_SetPos(Gauge *gauge, const Pos2W *pos2W)
{
    T *d = (T *)gauge;
    const T *s = (const T *)pos2W;
    *d = *s;
}
