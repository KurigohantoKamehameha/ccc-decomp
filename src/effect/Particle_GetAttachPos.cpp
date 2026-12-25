#include "game/effect.h"
#include "game/emitter.h"
#include "game/vec.h"
#include "game/model.h"
#include "game/particle.h"
#include "game/bone_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/position_keys_funcs.h"
#include "game/vfpu_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif

void Particle_GetAttachPos(Particle *particle, Vec3 *out, Emitter *emitter, int unused, Model *model)
{
    unsigned char mode = (unsigned int)(emitter->flags2 & 6) >> 1;
    Effect *effect;
    Vec3 pos;
    int skeleton;
    int attachKind;
    if (!mode) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }
    effect = (Effect *)EffectContext_GetEffect();
    pos = model ? particle->previousPosition : particle->position;
    attachKind = PositionKeys_GetAttachKind((char *)emitter->positionKeys);
    switch (attachKind) {
    case 6: {
        Particle *parent = (Particle *)ParticlePool_Get(particle->parent);
        if (parent) {
            ParticleNode *node = (ParticleNode *)ParticlePool_GetMatrixOrNull(parent->node);
            Vec3 tmp;
            float x = node->matrix.m[12], y = node->matrix.m[13], z = node->matrix.m[14];
            Vfpu_Vec3Set(&tmp, x, y, z);
            Vfpu_Vec3Add(&pos, &pos, &tmp);
        }
        break;
    }
    case 21:
        skeleton = effect->skeleton;
        if (skeleton) {
            if (mode == 1) {
                Vec3 tmp;
                Model_GetPosition((Model *)skeleton, &tmp);
                Vfpu_Vec3Add(&pos, &tmp, &pos);
            } else if (mode == 2) {
                Mat4A tmp;
                Model_GetRotation((char **)skeleton, &tmp);
                Mat4_TransformPoint((float *)&pos, (const float *)&pos, (const float *)&tmp);
            }
        }
        break;
    default:
        if ((unsigned)attachKind >= 0x1A && (unsigned)attachKind < 0x402) {
            skeleton = effect->skeleton;
            if (skeleton) {
                if (mode == 1) {
                    Vec3A tmp;
                    Bone_LoadPositionOrZero(&tmp, skeleton, attachKind - 0x1A);
                    Vfpu_Vec3Add(&pos, (Vec3 *)&tmp, &pos);
                } else if (mode == 2) {
                    Mat4A tmp;
                    Bone_LoadRotation(&tmp, skeleton, attachKind - 0x1A);
                    Mat4_TransformPoint((float *)&pos, (const float *)&pos, (const float *)&tmp);
                }
            }
        }
        break;
    }
    *out = pos;
}
#ifdef __cplusplus
}
#endif
