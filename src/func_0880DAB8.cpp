struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
void Vfpu_Vec3Normalize(V *, const V *);
float Vfpu_Sqrtf(float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(V &o, const V &a, const V &b) { const V *q = &b; V r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Mul(V &o, const V &a, float k) { V r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Nrm(V &o, const V &a) { V r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline float Len(const V &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
struct Point { float x, y, z; };
struct Actor { char p00[0x980]; int flags, path, index; float speed; char p990[0x90]; V pos; };
extern "C" { const Point *func_089683F0(int, int *); void Actor_SetPos(Actor *, float, float, float); void Actor_SetRotY(Actor *, float); float Actor_GetYaw(Actor *); float sceVfpuScalarAtan2(float, float); float func_08919A74(float, float); double fabs(double); extern const double D_089A8340; }
extern "C" void func_0880DAB8(Actor *a)
{
    V p0, p1, dir, d;
    int count;
    V t, n, t2;
    V *pt = &t, *pt2 = &t2;
    if (!(a->flags & 1) || (a->flags & 2))
        return;
    const Point *pts = func_089683F0(a->path, &count);
    if (!pts)
        return;
    const Point *q = &a->index[pts];
    p0.x = q[0].x;
    p0.y = q[0].y;
    p0.z = q[0].z;
    p1.x = q[1].x;
    p1.y = q[1].y;
    p1.z = q[1].z;
    Sub(t, p1, p0);
    dir = t;
    float seg = Len(dir);
    Nrm(t, dir);
    dir = t;
    Sub(t, a->pos, p0);
    d = t;
    float dist = Len(d);
    float step;
    if (dist + a->speed > seg) {
        a->index++;
        if (a->index == count - 1) {
            if (a->flags & 4) {
                a->index = 0;
                p0.x = a->index[pts].x;
                p0.y = a->index[pts].y;
                p0.z = a->index[pts].z;
                p1.x = pts[a->index + 1].x;
                p1.y = pts[a->index + 1].y;
                p1.z = pts[a->index + 1].z;
            } else {
                a->flags &= ~1;
                a->flags |= 2;
                Actor_SetPos(a, p1.x, p1.y, p1.z);
                return;
            }
        } else {
            p0 = p1;
            p1.x = pts[a->index + 1].x;
            p1.y = pts[a->index + 1].y;
            p1.z = pts[a->index + 1].z;
        }
        Actor_SetPos(a, p0.x, p0.y, p0.z);
        step = dist + a->speed - seg;
        Sub(t2, p1, p0);
        dir = t2;
        Nrm(t2, dir);
        dir = t2;
    } else
        step = a->speed;
    Mul(n, dir, step);
    Add(t, a->pos, n);
    p0 = t;
    Actor_SetPos(a, p0.x, p0.y, p0.z);
    if (a->flags & 8) {
        float want = sceVfpuScalarAtan2(dir.x, dir.z);
        float yaw = Actor_GetYaw(a);
        float diff = func_08919A74(want, yaw);
        if (fabs(diff) > D_089A8340) {
            if (diff < 0.0f)
                yaw -= 0.08726646f;
            else
                yaw += 0.08726646f;
        } else
            yaw = diff + yaw;
        Actor_SetRotY(a, yaw);
    }
}
