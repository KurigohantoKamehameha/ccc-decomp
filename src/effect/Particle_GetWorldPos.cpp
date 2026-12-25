#include "game/effect.h"
#include "game/vec.h"
#include "game/effect_context_funcs.h"
#include "game/particle.h"
#include "game/mat4_funcs.h"
#include "game/particle_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Particle_GetWorldPos(Particle *particle, Vec3 *out)
{
    int hasOffset = KeyAnim_IsFlag4((KeyAnim *)particle->offsetAnim);
    short flags;
    if (hasOffset) {
        Mat4 rotMatrix;
        Mat4_RotateYXZ(&rotMatrix, &rotMatrix, particle->rotation.x, particle->rotation.y, particle->rotation.z);
        Mat4_TransformDir((float *)out, (const float *)&particle->offset, (const float *)&rotMatrix);
        Vfpu_Vec3Add(out, out, &particle->position);
    } else {
        *out = particle->position;
    }
    flags = ((Effect *)EffectContext_GetEffect())->flags;
    hasOffset = 0;
    if ((flags & 1) || (flags & 2) || (flags & 4) || (flags & 0x20))
        hasOffset = 1;
    if (hasOffset)
        Mat4_TransformPoint(
            (float *)out, (const float *)out, (const float *)&((Effect *)EffectContext_GetEffect())->world);
}
}
