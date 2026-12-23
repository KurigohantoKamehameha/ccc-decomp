#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

struct O { int a; signed char flags; char p5[3]; float scale; struct Vec3 fC; struct Vec3 f18; };
extern float g_ParticleStep;
void *KeyAnim_Advance(struct O *, int, int, float); float KeyAnim_GetRatio(struct O *, int, int);
void RotAnim_Interpolate(struct O *, struct Vec3 *, int, int, void *, float);
void RotAnim_Update(struct O *o, int k)
{
    void *e = KeyAnim_Advance(o, k, 0x14, g_ParticleStep);
    float f;
    if (!e) return;
    f = KeyAnim_GetRatio(o, k, 0x14);
    if (f == 0.0f) return;
    RotAnim_Interpolate(o, &o->f18, k, 0x14, e, f);
    if (o->flags & 8) Vfpu_Vec3Add(&o->f18, &o->f18, &o->fC);
    if (o->scale != 0.0f) Vfpu_Vec3Scale(&o->f18, &o->f18, o->scale);
}
