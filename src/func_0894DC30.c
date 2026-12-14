typedef struct V { float x, y, z; } V;
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Normalize(V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
void Vfpu_Vec3Add(V *, const V *, const V *);
void func_0894DC30(V *out, const V *p)
{
    V d;
    V c;
    c.x = 240.0f;
    c.y = 136.0f;
    c.z = 0.0f;
    Vfpu_Vec3Sub(&d, &c, p);
    d.z = 0.0f;
    Vfpu_Vec3Normalize(&d, &d);
    Vfpu_Vec3Scale(out, &d, 552.0f);
    Vfpu_Vec3Add(out, out, p);
    if (out->x < 0.0f) out->x = 0.0f;
    if (out->x > 480.0f) out->x = 480.0f;
    if (out->y < 0.0f) out->y = 0.0f;
    if (out->y > 272.0f) out->y = 272.0f;
}
