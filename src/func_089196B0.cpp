struct Vec3 { float x, y, z; };
struct Mtx3 {
    Vec3 a;
    float pad0C;
    Vec3 b;
    float pad1C;
    Vec3 c;
    float pad2C;
};
extern "C" float __builtin_allegrex_sqrt_s(float);
extern "C" int func_089196B0(Mtx3 *a0) {
    float la = __builtin_allegrex_sqrt_s(a0->a.x * a0->a.x + a0->a.y * a0->a.y + a0->a.z * a0->a.z);
    float lb = __builtin_allegrex_sqrt_s(a0->b.x * a0->b.x + a0->b.y * a0->b.y + a0->b.z * a0->b.z);
    float lc = __builtin_allegrex_sqrt_s(a0->c.x * a0->c.x + a0->c.y * a0->c.y + a0->c.z * a0->c.z);
    if (la == 0.0f || lb == 0.0f || lc == 0.0f) return 0; a0->a.x /= la; a0->a.y /= la; a0->a.z /= la; a0->b.x /= lb; a0->b.y /= lb; a0->b.z /= lb; a0->c.x /= lc; a0->c.y /= lc; a0->c.z /= lc; return 1;
}
