#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

typedef struct P { char p0[0x10]; char d[0x80]; short flags; } P;
typedef struct O { char p0[0x9C]; Vec3 pos; char pA8[0x8C]; float rx, ry, rz; char p140[0x50]; char a[8]; char b[1]; } O;
int KeyAnim_IsFlag4(void *);
void Mat4_RotateYXZ(Mat4 *, Mat4 *, float, float, float);
void Mat4_TransformDir(Vec3 *, void *, Mat4 *);
P *EffectContext_GetEffect(void);
void Mat4_TransformPoint(Vec3 *, Vec3 *, void *);
void Particle_GetWorldPos(O *o, Vec3 *out)
{
    int on = KeyAnim_IsFlag4(o->a);
    short f;
    if (on) {
        Mat4 m;
        Mat4_RotateYXZ(&m, &m, o->rx, o->ry, o->rz);
        Mat4_TransformDir(out, o->b, &m);
        Vfpu_Vec3Add(out, out, &o->pos);
    } else {
        *out = o->pos;
    }
    f = EffectContext_GetEffect()->flags;
    on = 0;
    if ((f & 1) || (f & 2) || (f & 4) || (f & 0x20)) on = 1;
    if (on) Mat4_TransformPoint(out, out, EffectContext_GetEffect()->d);
}
