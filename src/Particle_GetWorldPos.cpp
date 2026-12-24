#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/particle.h"

extern "C" {
typedef struct P {
    char p0[0x10];
    char d[0x80];
    short flags;
} P;

int KeyAnim_IsFlag4(void *);
void Mat4_RotateYXZ(Mat4 *, Mat4 *, float, float, float);
void Mat4_TransformDir(Vec3 *, void *, Mat4 *);
P *EffectContext_GetEffect(void);
void Mat4_TransformPoint(Vec3 *, Vec3 *, void *);

void Particle_GetWorldPos(Particle *o, Vec3 *out)
{
    int on = KeyAnim_IsFlag4(o->offsetAnim);
    short f;
    if (on) {
        Mat4 m;
        Mat4_RotateYXZ(&m, &m, o->rotation.x, o->rotation.y, o->rotation.z);
        Mat4_TransformDir(out, ((char *)&o->offset), &m);
        Vfpu_Vec3Add(out, out, &o->position);
    } else {
        *out = o->position;
    }
    f = EffectContext_GetEffect()->flags;
    on = 0;
    if ((f & 1) || (f & 2) || (f & 4) || (f & 0x20))
        on = 1;
    if (on)
        Mat4_TransformPoint(out, out, EffectContext_GetEffect()->d);
}
}
