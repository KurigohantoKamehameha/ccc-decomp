#include "game/vec.h"
#include "game/effect_context_funcs.h"
#include "game/particle.h"
#include "game/mat4_funcs.h"
#include "game/particle_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
typedef struct P {
    char p0[0x10];
    char d[0x80];
    short flags;
} P;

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
    flags = ((P *)EffectContext_GetEffect())->flags;
    hasOffset = 0;
    if ((flags & 1) || (flags & 2) || (flags & 4) || (flags & 0x20))
        hasOffset = 1;
    if (hasOffset)
        Mat4_TransformPoint((float *)out, (const float *)out, (const float *)(((P *)EffectContext_GetEffect())->d));
}
}
