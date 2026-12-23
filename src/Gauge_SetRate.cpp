template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v >= lo ? (hi < v ? hi : v) : lo; }
struct S { char p[0x20]; float v; };
extern "C" void Gauge_SetRate(S *s, float v)
{
    s->v = Clamp<float>(v, 0.0f, 1.0f);
}
