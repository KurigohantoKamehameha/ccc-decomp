#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/particle.h"
#include "game/mat4_funcs.h"
#include "game/particle_funcs.h"
#include "game/key_anim_funcs.h"

extern "C" {
typedef struct P {
    char p0[0x10];
    char d[0x80];
    short flags;
} P;

P *EffectContext_GetEffect(void);

void Particle_GetWorldPos(Particle *o, Vec3 *out)
{
    int on = KeyAnim_IsFlag4((KeyAnim *)o->offsetAnim);
    short f;
    if (on) {
        Mat4 m;
        Mat4_RotateYXZ(&m, &m, o->rotation.x, o->rotation.y, o->rotation.z);
        Mat4_TransformDir((float *)out, (const float *)&o->offset, (const float *)&m);
        Vfpu_Vec3Add(out, out, &o->position);
    } else {
        *out = o->position;
    }
    f = EffectContext_GetEffect()->flags;
    on = 0;
    if ((f & 1) || (f & 2) || (f & 4) || (f & 0x20))
        on = 1;
    if (on)
        Mat4_TransformPoint((float *)out, (const float *)out, (const float *)(EffectContext_GetEffect()->d));
}
}
