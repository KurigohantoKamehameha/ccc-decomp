#include "game/vec.h"

typedef struct Cam { char pad[0xF8]; void *skel; } Cam;
typedef struct O { char p0[0xC]; void *key; char p10[0xD4 - 0x10]; signed char d4, d5; } O;
Cam *EffectContext_GetEffect(void);
unsigned short func_089560EC(void *);
int func_089560E0(void *);
Mat4A *Vfpu_Mat4Identity(Mat4A *);
void Mat4_TransformDir(Vec3 *, const Vec3 *, Mat4A *);
void Model_GetRotation(void *, Mat4A *);
void EffectCamera_GetView(Mat4A *);
void func_08998C74(Mat4A *, Mat4A *);
void Bone_LoadRotation(Mat4A *, void *, int);
void Vfpu_Vec3Normalize(Vec3 *, Vec3 *);
float Random_Sign(void);
float Random_Float01(void);
float Random_FloatSigned(void);
float func_08998954(const Vec3 *, const Vec3 *);
float func_089991EC(float);
void func_08998984(Vec3 *, const Vec3 *, const Vec3 *);
void Mat4_FromAxisAngle(Mat4A *, Mat4A *, Vec3 *, float);
float Math_DegToRad(float);
extern const Vec3 D_08A1F678;
extern const Vec3 D_08A1F684;
extern float D_08A1F750;
void Emitter_GetSpawnDirection(O *o, Vec3 *out, Mat4A *m, Vec3 *v, Vec3 *a, Vec3 *b, float ang, float rnd)
{
    Mat4A t;
    Cam *c = EffectContext_GetEffect();
    int kind = func_089560EC(o->key);
    int mode = func_089560E0(o->key);
    Vfpu_Mat4Identity(&t);
    switch (kind) {
        case 0:
        case 11:
        case 12:
        *out = *v;
        break;
        case 6:
        if (m && (o->d5 & 6) == 4) {
            Mat4_TransformDir(out, v, m);
        } else {
            *out = *v;
        }
        break;
        case 21:
        case 22: {
            void *sk = c->skel;
            if (sk && (o->d5 & 6) != 4) {
                Mat4A u;
                Model_GetRotation(sk, &u);
                Mat4_TransformDir(out, v, &u);
            } else {
                *out = *v;
            }
            break;
        }
        case 17:
        case 18: {
            Mat4A u;
            EffectCamera_GetView(&u);
            func_08998C74(&u, &u);
            Mat4_TransformDir(out, v, &u);
            break;
        }
        default:
        if ((unsigned int)kind >= 0x1A && (unsigned int)kind < 0x402) {
            void *sk = c->skel;
            if (sk && (o->d5 & 6) != 4) {
                Mat4A u;
                Bone_LoadRotation(&u, sk, kind - 0x1A);
                Mat4_TransformDir(out, v, &u);
            } else {
                *out = *v;
            }
        } else {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
        }
        break;
    }
    if (mode == 0) { } else if (mode == 1) {
        out->x = b->x - a->x;
        out->y = b->y - a->y;
        out->z = b->z - a->z;
        Vfpu_Vec3Normalize(out, out);
    } else if (mode == 2) {
        out->x = a->x - b->x;
        out->y = a->y - b->y;
        out->z = a->z - b->z;
        Vfpu_Vec3Normalize(out, out);
        ;
    }
    if (ang != 0.0f || rnd != 0.0f) {
        Vec3 ax;
        float s = Random_Sign();
        ang = s * (ang + Random_Float01() * rnd);
        if (ang != 0.0f) {
            if (func_089991EC(func_08998954(&D_08A1F678, out)) < 0.9999f)
            func_08998984(&ax, &D_08A1F678, out);
            else
            func_08998984(&ax, &D_08A1F684, out);
            if (out->x != 0.0f || out->y != 0.0f || out->z != 0.0f) {
                Mat4_FromAxisAngle(&t, &t, out, Random_FloatSigned() * D_08A1F750);
                Mat4_TransformDir(&ax, &ax, &t);
                Mat4_FromAxisAngle(&t, &t, &ax, Math_DegToRad(ang));
                Mat4_TransformDir(out, out, &t);
            }
        }
    }
}
