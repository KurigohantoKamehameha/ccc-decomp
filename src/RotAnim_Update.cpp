#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/value_anims.h"

extern "C" {
extern float g_ParticleStep;
void *KeyAnim_Advance(struct RotKeyAnim *, int, int, float);
float KeyAnim_GetRatio(struct RotKeyAnim *, int, int);
void RotAnim_Interpolate(struct RotKeyAnim *, struct Vec3 *, int, int, void *, float);

void RotAnim_Update(struct RotKeyAnim *o, int k)
{
    void *e = KeyAnim_Advance(o, k, 0x14, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio(o, k, 0x14);
    if (f == 0.0f)
        return;
    RotAnim_Interpolate(o, &o->angles, k, 0x14, e, f);
    if (o->flags & 8)
        Vfpu_Vec3Add(&o->angles, &o->angles, &o->velocity);
    if (o->scale != 0.0f)
        Vfpu_Vec3Scale(&o->angles, &o->angles, o->scale);
}
}
