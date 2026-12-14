struct __attribute__((aligned(16))) Vec { float x, y, z, w; };
struct V3 { float x, y, z; };
struct M { float m[16]; };
struct __attribute__((aligned(16))) M3 { float m[12]; };
extern "C" void Vfpu_Mat4Identity(M *);
extern "C" void Vfpu_Mat4Mul(M *, M *, M *);
extern "C" M *func_089407B4(M *);
extern "C" M *func_08940710(M *);
extern "C" void func_08946EA0(V3 *, V3 *, M *);
extern "C" void Vfpu_Vec3Scale(V3 *, V3 *, float);
extern "C" V3 *func_08940A28(V3 *out, V3 *in)
{
    M proj;
    M cam;
    M3 view;
    Vfpu_Mat4Identity((M *)&view);
    Vec p;
    p.x = in->x;
    p.y = in->y;
    p.z = in->z;
    Vfpu_Mat4Mul((M *)&view, func_089407B4(&proj), (M *)&view);
    V3 q;
    q.x = p.x;
    q.y = p.y;
    q.z = p.z;
    if (q.z == 0.0f) return 0;
    float w = 1.0f / -q.z;
    func_08946EA0(&q, &q, func_08940710(&cam));
    Vfpu_Vec3Scale(&q, &q, w);
    out->x = (q.x * 0.5f + 0.5f) * 480.0f;
    out->y = (q.y * -0.5f + 0.5f) * 272.0f;
    out->z = (q.z + 1.0f) * 16777215.0f;
    return out;
}
