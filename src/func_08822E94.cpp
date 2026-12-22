struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Normalize(V *, const V *);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Nrm(V &o, const V &a) { V r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
struct V4 { float x, y, z, w; } __attribute__((aligned(16)));
struct Mat { V4 r[4]; };
struct Cam { char p00[0x50]; char f50[0x2D0]; int f320; char p324[0x90]; float f3B4; int f3B8; };
struct Actor { char p00[0xC]; int kind; char p10[0x2C]; int f3C, f40; char p44[0xC]; float speed; char p54[4]; float accel; char p5C[0x184]; Mat world; char p220[0x20]; int pad; char p244[0x10]; float sx, sy; };
extern "C" {
void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998BD4(V4 *, Mat *, V4 *); float sceVfpuScalarAtan2(float, float);
float func_08998954(const V *, const V *); void func_08998984(V *, const V *, const V *); float func_0898946C(float); float func_088F2E00(void *);
extern Cam *D_08A27468; extern int D_08A28358; extern float D_08A2835C;
}
inline void Apply(V &v, Mat &m) { V4 r, q; q.x = v.x; q.y = v.y; q.z = v.z; q.w = 1.0f; func_08998BD4(&r, &m, &q); if (r.w != 0.0f) { v.x = r.x / r.w; v.y = r.y / r.w; v.z = r.z / r.w; } else { v.x = r.x; v.y = r.y; v.z = r.z; } }
extern "C" float func_08822E94(Actor *a, int *out)
{
    V t;
    Mat m;
    V fwd, in, n;
    char *view = D_08A27468->f50;
    int moved = 0;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 1.0f;
    float base = sceVfpuScalarAtan2(a->world.r[2].x, a->world.r[2].z);
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotY(&m, &m, base);
    Apply(fwd, m);
    Nrm(t, fwd);
    fwd = t;
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = 0.0f;
    if (a->sx != 0.0f || a->sy != 0.0f) {
        in.x = a->sx;
        in.z = -a->sy;
        moved = 1;
    } else {
        if (a->pad & 2) {
            in.x = -1.0f;
            moved = 1;
        } else if (a->pad & 1) {
            in.x = 1.0f;
            moved = 1;
        }
        if (a->pad & 4) {
            in.z = -1.0f;
            moved = 1;
        } else if (a->pad & 8) {
            in.z = 1.0f;
            moved = 1;
        }
    }
    if (!(a->f3C & 4) && (a->speed != 0.0f || a->accel != 0.0f)) {
        if (out) {
            *out = 1;
            return 0.0f;
        }
    } else if (out)
        *out = moved;
    if (moved) {
        Nrm(n, in);
        V *pn = &n;
        in = n;
        float yaw;
        if (a->kind != 0 || !(D_08A28358 & 1))
            yaw = func_088F2E00(view);
        else
            yaw = D_08A2835C;
        if (!(a->kind | (D_08A28358 & 1))) {
            if (D_08A27468->f320 != 1 && D_08A27468->f3B8 < 0x1E)
                yaw = D_08A27468->f3B4;
        }
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotY(&m, &m, -yaw);
        Apply(in, m);
        Nrm(n, in);
        in = n;
        yaw = func_08998954(&fwd, &in);
        if (yaw >= 0.99995f)
            yaw = 1.0f;
        else if (yaw <= -0.99995f)
            yaw = -1.0f;
        yaw = func_0898946C(yaw);
        func_08998984(pn, &fwd, &in);
        fwd = n;
        if (fwd.y < 0.0f)
            yaw = -yaw;
        return yaw;
    }
    return 0.0f;
}
