#include "game/particle.h"
#include "game/vec.h"

#ifdef __cplusplus
extern "C" {
#endif

extern Vec4A D_08A1F7BC, D_08A1F7B0;
void Vfpu_Mat4Identity(Mat44A *);
void Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
void Vfpu_Vec3Sub(Vec4A *, const float *, const float *);
void Vfpu_Vec3Normalize(Vec4A *, const Vec4A *);
float Vfpu_Vec3Dot(const Vec4A *, const Vec4A *);
void Vfpu_Vec3Cross(Vec4A *, const Vec4A *, const Vec4A *);
float sceVfpuScalarAcos(float);
void Mat4_FromAxisAngle(Mat44A *, const Mat44A *, const Vec4A *, float);
void Mat4_RotateYXZ(Mat44A *, const Mat44A *, float, float, float);
int KeyAnim_IsFlag4(void *);
void sceVfpuMatrix4RotX(Mat44A *, const Mat44A *, float);
void sceVfpuMatrix4RotY(Mat44A *, const Mat44A *, float);
void sceVfpuMatrix4RotZ(Mat44A *, const Mat44A *, float);

static inline void Align(Mat44A *a, const Vec4A *ref, const Vec4A *d, Vec4A *ax, float *flip)
{
    float dot = Vfpu_Vec3Dot(ref, d);
    if (dot >= 0.999999f) {
        Vfpu_Mat4Identity(a);
        return;
    }
    if (dot <= -0.999999f) {
        Vfpu_Mat4Identity(a);
        *flip = -1.0f;
        return;
    }
    Vfpu_Vec3Cross(ax, ref, d);
    if (!(ax->x == 0.0f && ax->y == 0.0f && ax->z == 0.0f))
        Mat4_FromAxisAngle(a, a, ax, sceVfpuScalarAcos(dot));
}

static inline void Rot3(Particle *o, float x, float y, float z)
{
    if (x != 0.0f && y == 0.0f && z == 0.0f)
        sceVfpuMatrix4RotX(((Mat44A *)&o->matrix), ((Mat44A *)&o->matrix), x);
    else if (x == 0.0f && y != 0.0f && z == 0.0f)
        sceVfpuMatrix4RotY(((Mat44A *)&o->matrix), ((Mat44A *)&o->matrix), y);
    else if (x == 0.0f && y == 0.0f && z != 0.0f)
        sceVfpuMatrix4RotZ(((Mat44A *)&o->matrix), ((Mat44A *)&o->matrix), z);
    else
        Mat4_RotateYXZ(((Mat44A *)&o->matrix), ((Mat44A *)&o->matrix), x, y, z);
}

static inline void Sw(Particle *o, Mat44A *pc, Mat44A *pd, int mode)
{
    switch (mode) {
    case 0:
    case 1:
        if (KeyAnim_IsFlag4(o->offsetAnim))
            Mat4_RotateYXZ(((Mat44A *)&o->matrix), ((Mat44A *)&o->matrix), o->rotation.x, o->rotation.y, o->rotation.z);
        else
            sceVfpuMatrix4RotZ(((Mat44A *)&o->matrix), ((Mat44A *)&o->matrix), o->rotation.z);
        break;
    case 2:
    case 3:
        if (KeyAnim_IsFlag4(o->offsetAnim))
            Mat4_RotateYXZ(((Mat44A *)&o->matrix), ((Mat44A *)&o->matrix), o->rotation.x, o->rotation.y, o->rotation.z);
        else {
            sceVfpuMatrix4RotX(pc, pc, o->rotation.x);
            sceVfpuMatrix4RotZ(pd, pd, o->rotation.z);
            Vfpu_Mat4Mul(((Mat44A *)&o->matrix), pc, pd);
        }
        break;
    case 4:
    case 5:
    case 6:
        Rot3(o, o->rotation.x, o->rotation.y, o->rotation.z);
        break;
    }
}

static inline void Rot(Particle *o, int mode)
{
    Mat44A c, d;
    Vfpu_Mat4Identity(&c);
    Vfpu_Mat4Identity(&d);
    Vfpu_Mat4Identity(((Mat44A *)&o->matrix));
    int k = mode;
    Sw(o, &c, &d, k);
}

void Particle_UpdateRotation(Particle *o, int mode, int arg2)
{
    if (o->flags & 0x20)
        return;
    if (mode == 7) {
        Vec4A d, ax;
        Mat44A a, b;
        d.x = 0.0f;
        d.y = 0.0f;
        d.z = 0.0f;
        ax.x = 0.0f;
        ax.y = 0.0f;
        ax.z = 0.0f;
        ax.w = 1.0f;
        Vfpu_Mat4Identity(&a);
        Vfpu_Mat4Identity(&b);
        Vfpu_Mat4Identity(((Mat44A *)&o->matrix));
        Vfpu_Vec3Sub(&d, ((float *)&o->position), ((float *)&o->previousPosition));
        Vfpu_Vec3Normalize(&d, &d);
        if (o->state & 4) {
            Align(&a, &D_08A1F7BC, &d, &ax, &a.m[2][2]);
        } else {
            Align(&a, &D_08A1F7B0, &d, &ax, &a.m[1][1]);
        }
        Mat4_RotateYXZ(&b, &b, o->rotation.x, o->rotation.y, o->rotation.z);
        Vfpu_Mat4Mul(((Mat44A *)&o->matrix), &a, &b);
    } else {
        Rot(o, mode);
    }
}
#ifdef __cplusplus
}
#endif
