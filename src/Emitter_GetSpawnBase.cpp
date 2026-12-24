#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"
#include "game/effect.h"
#include "game/bone_funcs.h"
#include "game/bone_ref_funcs.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/mat4_funcs.h"
#include "game/math_funcs.h"
#include "game/model_funcs.h"
#include "game/position_keys_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Particle_GetAttachPos(Particle *, Vec3 *, Emitter *, void *, int);

static __inline unsigned char Mode(Emitter *o)
{
    return ((unsigned)(o->flags2 & 6)) >> 1;
}

void Emitter_GetSpawnBase(Emitter *o, Vec3 *out, Vec3 *d, Particle *q, Vec3 *src)
{
    Effect *g = (Effect *)EffectContext_GetEffect();
    unsigned m = PositionKeys_GetAttachKind((char *)o->positionKeys);
    switch (m) {
    case 0:
    case 12:
        *out = *src;
        break;
    case 6:
        if (q && !(o->flags2 & 6)) {
            Vec3 t;
            if (Mode((Emitter *)EmitterPool_GetParent(o->id))) {
                Particle_GetAttachPos(q, &t, o, g->tracks, o->rate.interval <= 0.0f);
            } else {
                Vec3 *w = !(o->rate.interval <= 0.0f) ? &q->position : &q->previousPosition;
                t = *w;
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
        EffectCamera_GetBasis((Mat44 *)&a);
        EffectCamera_GetEye(&v);
        out->x = src->x;
        out->y = 0.0f;
        out->z = src->z;
        Mat4_TransformDir((float *)out, (const float *)out, (const float *)&a);
        out->x += v.x;
        out->y = src->y;
        out->z += v.z;
        break;
    }
    case 17:
    case 18: {
        int k = o->flags2 & 6;
        if (k == 0) {
            Mat4A a, b, c;
            Vec3 v;
            Vfpu_Mat4Identity(&b);
            Vfpu_Mat4Identity(&a);
            EffectCamera_GetBasis((Mat44 *)&a);
            EffectCamera_GetEye(&v);
            sceVfpuMatrix4RotY(&b, &b, Math_DegToRad(180.0f));
            Vfpu_Mat4Mul(&c, &a, &b);
            Mat4_TransformDir((float *)out, (const float *)src, (const float *)&c);
            Vfpu_Vec3Add(out, &v, out);
        } else if (k == 2) {
            Mat4A a, b, c;
            Vfpu_Mat4Identity(&b);
            Vfpu_Mat4Identity(&a);
            EffectCamera_GetBasis((Mat44 *)&a);
            sceVfpuMatrix4RotY(&b, &b, Math_DegToRad(180.0f));
            Vfpu_Mat4Mul(&c, &a, &b);
            Mat4_TransformDir((float *)out, (const float *)src, (const float *)&c);
        } else {
            *out = *src;
        }
    } break;
    case 21:
        if (g->skeleton && !(o->flags2 & 6)) {
            Vec3 t;
            Model_GetPosition((Model *)g->skeleton, &t);
            Vfpu_Vec3Add(out, &t, src);
        } else {
            *out = *src;
        }
        break;
    case 22:
        if (g->skeleton && !(o->flags2 & 6)) {
            Vec3 t;
            Model_GetPosition((Model *)g->skeleton, &t);
            out->x = src->x + t.x;
            out->y = src->y;
            out->z = src->z + t.z;
        } else {
            *out = *src;
        }
        break;
    default:
        if (m >= 0x1A && m < 0x402) {
            if (BoneRef_IsValid((void *)g->skeleton) && !(o->flags2 & 6)) {
                Vec3 t;
                Bone_LoadPositionOrZero(&t, (int)((void *)g->skeleton), m - 0x1A);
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
        if (src->x != out->x || src->y != out->y || src->z != out->z)
            Vfpu_Vec3Sub(d, out, src);
        else
            *d = *out;
    }
}
}
