#include "game/vec.h"
#include "game/particle.h"
typedef struct O { char *k0, *k4; char p8[0x9C - 8]; float f9C; char pA0[0xD5 - 0xA0]; signed char d5; char pD6[2]; short d8; } O;
typedef struct G { char p0[8]; void *f8; char pC[0xF8 - 0xC]; void *fF8; } G;
    G *EffectContext_GetEffect(void); unsigned func_089560B4(char *); O *EmitterPool_GetParent(short); void Particle_GetAttachPos(Particle *, Vec3 *, O *, void *, int); void Vfpu_Vec3Add(Vec3 *, Vec3 *, Vec3 *); void Vfpu_Vec3Sub(Vec3 *, Vec3 *, Vec3 *);
    void EffectCamera_GetBasis(Mat4A *); void EffectCamera_GetEye(Vec3 *); void Mat4_TransformDir(Vec3 *, Vec3 *, Mat4A *); void Vfpu_Mat4Identity(Mat4A *); void Vfpu_Mat4Mul(Mat4A *, Mat4A *, Mat4A *); float Math_DegToRad(float); void sceVfpuMatrix4RotY(Mat4A *, Mat4A *, float);
    void Model_GetPosition(void *, Vec3 *); int BoneRef_IsValid(void *); void Bone_LoadPositionOrZero(Vec3 *, void *, int);
static __inline unsigned char Mode(O *o) { return ((unsigned)(o->d5 & 6)) >> 1; }
void Emitter_GetSpawnBase(O *o, Vec3 *out, Vec3 *d, Particle *q, Vec3 *src)
{
    G *g = EffectContext_GetEffect();
    unsigned m = func_089560B4(o->k4);
    switch (m) {
        case 0: case 12:
        *out = *src;
        break;
        case 6:
        if (q && !(o->d5 & 6)) {
            Vec3 t;
            if (Mode(EmitterPool_GetParent(o->d8))) {
                Particle_GetAttachPos(q, &t, o, g->f8, o->f9C <= 0.0f);
            } else {
                Vec3 *w = !(o->f9C <= 0.0f) ? &q->position : &q->previousPosition; t = *w;
            }
            Vfpu_Vec3Add(out, &t, src);
        } else {
            *out = *src;
        }
        break;
        case 11:
        out->x = src->x + 240.0f;
        out->y = src->y + 136.0f;
        out->z = src->z;
        break;
        case 16: {
            Mat4A a;
            Vec3 v;
            EffectCamera_GetBasis(&a);
            EffectCamera_GetEye(&v);
            out->x = src->x;
            out->y = 0.0f;
            out->z = src->z;
            Mat4_TransformDir(out, out, &a);
            out->x += v.x;
            out->y = src->y;
            out->z += v.z;
            break;
        }
        case 17: case 18:
        { int k = o->d5 & 6; if (k == 0) {
                Mat4A a, b, c;
                Vec3 v;
                Vfpu_Mat4Identity(&b);
                Vfpu_Mat4Identity(&a);
                EffectCamera_GetBasis(&a);
                EffectCamera_GetEye(&v);
                sceVfpuMatrix4RotY(&b, &b, Math_DegToRad(180.0f));
                Vfpu_Mat4Mul(&c, &a, &b);
                Mat4_TransformDir(out, src, &c);
                Vfpu_Vec3Add(out, &v, out);
            } else if (k == 2) {
                Mat4A a, b, c;
                Vfpu_Mat4Identity(&b);
                Vfpu_Mat4Identity(&a);
                EffectCamera_GetBasis(&a);
                sceVfpuMatrix4RotY(&b, &b, Math_DegToRad(180.0f));
                Vfpu_Mat4Mul(&c, &a, &b);
                Mat4_TransformDir(out, src, &c);
            } else {
                *out = *src;
            } }
        break;
        case 21:
        if (g->fF8 && !(o->d5 & 6)) {
            Vec3 t;
            Model_GetPosition(g->fF8, &t);
            Vfpu_Vec3Add(out, &t, src);
        } else {
            *out = *src;
        }
        break;
        case 22:
        if (g->fF8 && !(o->d5 & 6)) {
            Vec3 t;
            Model_GetPosition(g->fF8, &t);
            out->x = src->x + t.x;
            out->y = src->y;
            out->z = src->z + t.z;
        } else {
            *out = *src;
        }
        break;
        default:
        if (m >= 0x1A && m < 0x402) {
            if (BoneRef_IsValid(g->fF8) && !(o->d5 & 6)) {
                Vec3 t;
                Bone_LoadPositionOrZero(&t, g->fF8, m - 0x1A);
                Vfpu_Vec3Add(out, &t, src);
            } else {
                *out = *src;
            }
        } else {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
        }
        break;
    }
    if (d) {
        if (src->x != out->x || src->y != out->y || src->z != out->z) Vfpu_Vec3Sub(d, out, src);
        else *d = *out;
    }
}
