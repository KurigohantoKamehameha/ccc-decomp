#ifdef __cplusplus
extern "C" {
#endif
typedef struct __attribute__((aligned(16))) M4 { float m[4][4]; } M4;
typedef struct __attribute__((aligned(16))) V4 { float x, y, z, w; } V4;
typedef struct Obj { M4 mat; char p40[0x5C]; float a[3], b[3]; char pB4[0x134 - 0xB4]; float rx, ry, rz; char p140[0x50]; char sub[0xAC]; signed char f23C, f23D; } Obj;
extern V4 D_08A1F7BC, D_08A1F7B0;
void Vfpu_Mat4Identity(M4 *);
void Vfpu_Mat4Mul(M4 *, const M4 *, const M4 *);
void Vfpu_Vec3Sub(V4 *, const float *, const float *);
void Vfpu_Vec3Normalize(V4 *, const V4 *);
float func_08998954(const V4 *, const V4 *);
void func_08998984(V4 *, const V4 *, const V4 *);
float sceVfpuScalarAcos(float);
void func_08947020(M4 *, const M4 *, const V4 *, float);
void func_08947140(M4 *, const M4 *, float, float, float);
int func_08944860(void *);
void sceVfpuMatrix4RotX(M4 *, const M4 *, float);
void sceVfpuMatrix4RotY(M4 *, const M4 *, float);
void sceVfpuMatrix4RotZ(M4 *, const M4 *, float);
static inline void Align(M4 *a, const V4 *ref, const V4 *d, V4 *ax, float *flip) {
    float dot = func_08998954(ref, d);
    if (dot >= 0.999999f) { Vfpu_Mat4Identity(a); return; }
    if (dot <= -0.999999f) { Vfpu_Mat4Identity(a); *flip = -1.0f; return; }
    func_08998984(ax, ref, d);
    if (!(ax->x == 0.0f && ax->y == 0.0f && ax->z == 0.0f)) func_08947020(a, a, ax, sceVfpuScalarAcos(dot));
}
static inline void Rot3(Obj *o, float x, float y, float z) {
            if (x != 0.0f && y == 0.0f && z == 0.0f) sceVfpuMatrix4RotX(&o->mat, &o->mat, x);
            else if (x == 0.0f && y != 0.0f && z == 0.0f) sceVfpuMatrix4RotY(&o->mat, &o->mat, y);
            else if (x == 0.0f && y == 0.0f && z != 0.0f) sceVfpuMatrix4RotZ(&o->mat, &o->mat, z);
            else func_08947140(&o->mat, &o->mat, x, y, z);
}
static inline void Sw(Obj *o, M4 *pc, M4 *pd, int mode) {
        switch (mode) {
        case 0: case 1:
            if (func_08944860(o->sub)) func_08947140(&o->mat, &o->mat, o->rx, o->ry, o->rz);
            else sceVfpuMatrix4RotZ(&o->mat, &o->mat, o->rz);
            break;
        case 2: case 3:
            if (func_08944860(o->sub)) func_08947140(&o->mat, &o->mat, o->rx, o->ry, o->rz);
            else {
                sceVfpuMatrix4RotX(pc, pc, o->rx);
                sceVfpuMatrix4RotZ(pd, pd, o->rz);
                Vfpu_Mat4Mul(&o->mat, pc, pd);
            }
            break;
        case 4: case 5: case 6: Rot3(o, o->rx, o->ry, o->rz); break;
        }
}
static inline void Rot(Obj *o, int mode) {
        M4 c, d;
        Vfpu_Mat4Identity(&c);
        Vfpu_Mat4Identity(&d);
        Vfpu_Mat4Identity(&o->mat);
        int k = mode; Sw(o, &c, &d, k);
}
void func_0894A914(Obj *o, int mode) {
    if (o->f23D & 0x20) return;
    if (mode == 7) {
        V4 d, ax; M4 a, b;
        d.x = 0.0f; d.y = 0.0f; d.z = 0.0f;
        ax.x = 0.0f; ax.y = 0.0f; ax.z = 0.0f; ax.w = 1.0f;
        Vfpu_Mat4Identity(&a);
        Vfpu_Mat4Identity(&b);
        Vfpu_Mat4Identity(&o->mat);
        Vfpu_Vec3Sub(&d, o->a, o->b);
        Vfpu_Vec3Normalize(&d, &d);
        if (o->f23C & 4) {
            Align(&a, &D_08A1F7BC, &d, &ax, &a.m[2][2]);
        } else {
            Align(&a, &D_08A1F7B0, &d, &ax, &a.m[1][1]);
        }
        func_08947140(&b, &b, o->rx, o->ry, o->rz);
        Vfpu_Mat4Mul(&o->mat, &a, &b);
    } else { Rot(o, mode); }
}
#ifdef __cplusplus
}
#endif
