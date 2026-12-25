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
    int on = KeyAnim_IsFlag4((KeyAnim *)particle->offsetAnim);
    short f;
    if (on) {
        Mat4 m;
        Mat4_RotateYXZ(&m, &m, particle->rotation.x, particle->rotation.y, particle->rotation.z);
        Mat4_TransformDir((float *)out, (const float *)&particle->offset, (const float *)&m);
        Vfpu_Vec3Add(out, out, &particle->position);
    } else {
        *out = particle->position;
    }
    f = ((P *)EffectContext_GetEffect())->flags;
    on = 0;
    if ((f & 1) || (f & 2) || (f & 4) || (f & 0x20))
        on = 1;
    if (on)
        Mat4_TransformPoint((float *)out, (const float *)out, (const float *)(((P *)EffectContext_GetEffect())->d));
}
}
