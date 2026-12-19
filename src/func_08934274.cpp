extern "C" {

typedef struct __attribute__((aligned(16))) {
    float m[4][4];
} Mat4;
typedef struct __attribute__((aligned(16))) {
    float x, y, z, w;
} Vec4;
typedef struct __attribute__((aligned(16))) {
    float x, y, z;
    int w;
} Vec3W;
typedef struct {
    char pad00[0x380];
    Vec3W f380;
} Actor;
extern void Actor_GetPos(Actor *, Vec3W *);
extern void Vfpu_Vec3Sub(Vec3W *, Vec3W *, Vec3W *);
extern void Vfpu_Vec3Normalize(Vec3W *, Vec3W *);
extern void Vfpu_Mat4Identity(Mat4 *);
extern float func_08809580(Actor *);
extern void sceVfpuMatrix4RotY(Mat4 *, Mat4 *, float);
extern void func_08998BD4(Vec4 *, Mat4 *, Vec4 *);
extern float func_08919B28(Vec3W *, Vec3W *);
static inline void vsub(Vec3W *dst, Vec3W *a, Vec3W *b, Vec3W *t) {
    Vec3W r;
    Vfpu_Vec3Sub(&r, a, b);
    t->x = r.x;
    t->y = r.y;
    t->z = r.z;
    *dst = *t;
}
static inline void vnorm(Vec3W *dst, Vec3W *a, Vec3W *t) {
    Vec3W r;
    Vfpu_Vec3Normalize(&r, a);
    t->x = r.x;
    t->y = r.y;
    t->z = r.z;
    *dst = *t;
}
static inline void xform(Vec3W *v, Mat4 *m) {
    Vec4 out, in;
    in.x = v->x;
    in.y = v->y;
    in.z = v->z;
    in.w = 1.0f;
    func_08998BD4(&out, m, &in);
    if (out.w != 0.0f) {
        v->x = out.x / out.w;
        v->y = out.y / out.w;
        v->z = out.z / out.w;
    } else {
        v->x = out.x;
        v->y = out.y;
        v->z = out.z;
    }
}
int func_08934274(Actor *a, float fov) {
    Vec3W t0;
    Mat4 m;
    Vec3W v50;
    Vec3W v60;
    Actor_GetPos(a, &v50);
    v60 = a->f380;
    v60.y += 2.0f;
    vsub(&v60, &v60, &v50, &t0);
    vnorm(&v60, &v60, &t0);
    v50.x = 0.0f;
    v50.y = 0.0f;
    v50.z = 1.0f;
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotY(&m, &m, func_08809580(a));
    xform(&v50, &m);
    vnorm(&v50, &v50, &t0);
    float ang = func_08919B28(&v50, &v60);
    float half = fov * 0.5f;
    if (ang * 57.29578f < half) {
        return 1;
    }
    return 0;
}

}
