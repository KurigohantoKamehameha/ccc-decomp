#include "game/vec.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Obj { Mat44A mat; char p40[0x5C]; float a[3], b[3]; char pB4[0x134 - 0xB4]; float rx, ry, rz; char p140[0x50]; char sub[0xAC]; signed char f23C, f23D; } Obj;
extern Vec4A D_08A1F7BC, D_08A1F7B0;
void Vfpu_Mat4Identity(Mat44A *);
void Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
void Vfpu_Vec3Sub(Vec4A *, const float *, const float *);
void Vfpu_Vec3Normalize(Vec4A *, const Vec4A *);
float func_08998954(const Vec4A *, const Vec4A *);
void func_08998984(Vec4A *, const Vec4A *, const Vec4A *);
float sceVfpuScalarAcos(float);
void Mat4_FromAxisAngle(Mat44A *, const Mat44A *, const Vec4A *, float);
void Mat4_RotateYXZ(Mat44A *, const Mat44A *, float, float, float);
int KeyAnim_IsFlag4(void *);
void sceVfpuMatrix4RotX(Mat44A *, const Mat44A *, float);
void sceVfpuMatrix4RotY(Mat44A *, const Mat44A *, float);
void sceVfpuMatrix4RotZ(Mat44A *, const Mat44A *, float);
static inline void Align(Mat44A *a, const Vec4A *ref, const Vec4A *d, Vec4A *ax, float *flip) {
    float dot = func_08998954(ref, d);
    if (dot >= 0.999999f) { Vfpu_Mat4Identity(a); return; }
    if (dot <= -0.999999f) { Vfpu_Mat4Identity(a); *flip = -1.0f; return; }
    func_08998984(ax, ref, d);
    if (!(ax->x == 0.0f && ax->y == 0.0f && ax->z == 0.0f)) Mat4_FromAxisAngle(a, a, ax, sceVfpuScalarAcos(dot));
}
static inline void Rot3(Obj *o, float x, float y, float z) {
            if (x != 0.0f && y == 0.0f && z == 0.0f) sceVfpuMatrix4RotX(&o->mat, &o->mat, x);
            else if (x == 0.0f && y != 0.0f && z == 0.0f) sceVfpuMatrix4RotY(&o->mat, &o->mat, y);
            else if (x == 0.0f && y == 0.0f && z != 0.0f) sceVfpuMatrix4RotZ(&o->mat, &o->mat, z);
            else Mat4_RotateYXZ(&o->mat, &o->mat, x, y, z);
}
static inline void Sw(Obj *o, Mat44A *pc, Mat44A *pd, int mode) {
        switch (mode) {
        case 0: case 1:
            if (KeyAnim_IsFlag4(o->sub)) Mat4_RotateYXZ(&o->mat, &o->mat, o->rx, o->ry, o->rz);
            else sceVfpuMatrix4RotZ(&o->mat, &o->mat, o->rz);
            break;
        case 2: case 3:
            if (KeyAnim_IsFlag4(o->sub)) Mat4_RotateYXZ(&o->mat, &o->mat, o->rx, o->ry, o->rz);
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
        Mat44A c, d;
        Vfpu_Mat4Identity(&c);
        Vfpu_Mat4Identity(&d);
        Vfpu_Mat4Identity(&o->mat);
        int k = mode; Sw(o, &c, &d, k);
}
void Particle_UpdateRotation(Obj *o, int mode) {
    if (o->f23D & 0x20) return;
    if (mode == 7) {
        Vec4A d, ax; Mat44A a, b;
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
        Mat4_RotateYXZ(&b, &b, o->rx, o->ry, o->rz);
        Vfpu_Mat4Mul(&o->mat, &a, &b);
    } else { Rot(o, mode); }
}
#ifdef __cplusplus
}
#endif
