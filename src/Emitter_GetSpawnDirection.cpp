#include "game/vec.h"
#include "game/emitter.h"
#include "game/effect.h"
#include "game/bone_funcs.h"
#include "game/direction_keys_funcs.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/emitter_funcs.h"
#include "game/mat4_funcs.h"
#include "game/math_funcs.h"
#include "game/model_funcs.h"
#include "game/random_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/force_anim_globals.h"

extern "C" {
extern const Vec3 D_08A1F678;
extern const Vec3 D_08A1F684;

void Emitter_GetSpawnDirection(Emitter *o, Vec3 *out, Mat4A *m, Vec3 *v, Vec3 *a, Vec3 *b, float ang, float rnd)
{
    Mat4A t;
    Effect *c = (Effect *)EffectContext_GetEffect();
    int kind = DirectionKeys_GetAttachKind((char *)o->directionKeys);
    int mode = DirectionKeys_GetMode((char *)o->directionKeys);
    Vfpu_Mat4Identity(&t);
    switch (kind) {
    case 0:
    case 11:
    case 12:
        *out = *v;
        break;
    case 6:
        if (m && (o->flags2 & 6) == 4) {
            Mat4_TransformDir((float *)out, (const float *)v, (const float *)m);
        } else {
            *out = *v;
        }
        break;
    case 21:
    case 22: {
        void *sk = (void *)c->skeleton;
        if (sk && (o->flags2 & 6) != 4) {
            Mat4A u;
            Model_GetRotation((char **)sk, &u);
            Mat4_TransformDir((float *)out, (const float *)v, (const float *)&u);
        } else {
            *out = *v;
        }
        break;
    }
    case 17:
    case 18: {
        Mat4A u;
        EffectCamera_GetView(&u);
        Vfpu_Mat4InverseRigid(&u, &u);
        Mat4_TransformDir((float *)out, (const float *)v, (const float *)&u);
        break;
    }
    default:
        if ((unsigned int)kind >= 0x1A && (unsigned int)kind < 0x402) {
            void *sk = (void *)c->skeleton;
            if (sk && (o->flags2 & 6) != 4) {
                Mat4A u;
                Bone_LoadRotation(&u, (int)sk, kind - 0x1A);
                Mat4_TransformDir((float *)out, (const float *)v, (const float *)&u);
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
    if (mode == 0) {
    } else if (mode == 1) {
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
            if (Vfpu_Fabsf(Vfpu_Vec3Dot(&D_08A1F678, out)) < 0.9999f)
                Vfpu_Vec3Cross(&ax, &D_08A1F678, out);
            else
                Vfpu_Vec3Cross(&ax, &D_08A1F684, out);
            if (out->x != 0.0f || out->y != 0.0f || out->z != 0.0f) {
                Mat4_FromAxisAngle((Mat4 *)&t, &t, (Vec4 *)out, Random_FloatSigned() * D_08A1F750);
                Mat4_TransformDir((float *)&ax, (const float *)&ax, (const float *)&t);
                Mat4_FromAxisAngle((Mat4 *)&t, &t, (Vec4 *)&ax, Math_DegToRad(ang));
                Mat4_TransformDir((float *)out, (const float *)out, (const float *)&t);
            }
        }
    }
}
}
