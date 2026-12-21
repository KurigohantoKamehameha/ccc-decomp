template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v >= lo ? (hi < v ? hi : v) : lo; }
struct S { char p[0x20]; float v; };
extern "C" void func_08878E78(S *s, float v)
{
    s->v = Clamp<float>(v, 0.0f, 1.0f);
}
