template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v >= lo ? (hi < v ? hi : v) : lo; }
struct S { char p[0x104]; int whole; char q[0x3F8]; float v; };
extern "C" void func_08809A64(S *s, float v)
{
    float r = Clamp<float>(v, 0.0f, 10.0f);
    s->whole = (int)r;
    s->v = r * 2.0f;
}
