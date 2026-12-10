extern "C" {

struct V { float x, y, z, w; V() {} V(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} V(const V &o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
float func_08999498(float v);
void func_0891A150(V *out, V *in)
{
    float s = func_08999498(in->x * in->x + in->z * in->z);
    if (s != 0.0f)
        s = 1.0f / s;
    *out = V(in->x * s, 0.0f, in->z * s, 0.0f);
}

}
