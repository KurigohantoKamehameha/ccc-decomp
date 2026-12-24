#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/value_anims.h"

extern "C" {
extern float g_ParticleStep;
void *KeyAnim_Advance(struct RotKeyAnim *, int, int, float);
float KeyAnim_GetRatio(struct RotKeyAnim *, int, int);
void RotAnim_Interpolate(struct RotKeyAnim *, struct Vec3 *, int, int, void *, float);

void RotAnim_Update(RotKeyAnim *rotKeyAnim, int k)
{
    void *e = KeyAnim_Advance(rotKeyAnim, k, 0x14, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio(rotKeyAnim, k, 0x14);
    if (f == 0.0f)
        return;
    RotAnim_Interpolate(rotKeyAnim, &rotKeyAnim->angles, k, 0x14, e, f);
    if (rotKeyAnim->flags & 8)
        Vfpu_Vec3Add(&rotKeyAnim->angles, &rotKeyAnim->angles, &rotKeyAnim->velocity);
    if (rotKeyAnim->scale != 0.0f)
        Vfpu_Vec3Scale(&rotKeyAnim->angles, &rotKeyAnim->angles, rotKeyAnim->scale);
}
}
