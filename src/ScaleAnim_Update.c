#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

struct O { int a; signed char flags; char p5[3]; struct Vec3 f8; struct Vec3 f14; };
extern float g_ParticleStep;
void *KeyAnim_Advance(struct O *, int, int, float); float KeyAnim_GetRatio(struct O *, int, int);
void ScaleAnim_Interpolate(struct O *, struct Vec3 *, int, int, void *, float);
void func_08998824(struct Vec3 *, struct Vec3 *, struct Vec3 *);
float func_08956110(int);
void ScaleAnim_Update(struct O *o, int k)
{
    void *e = KeyAnim_Advance(o, k, 0x14, g_ParticleStep);
    float f;
    if (!e) return;
    f = KeyAnim_GetRatio(o, k, 0x14);
    if (f == 0.0f) return;
    ScaleAnim_Interpolate(o, &o->f14, k, 0x14, e, f);
    if (o->flags & 8) func_08998824(&o->f14, &o->f14, &o->f8);
    if (o->flags & 4) Vfpu_Vec3Scale(&o->f14, &o->f14, func_08956110(k));
}
