#include "game/vec.h"
#include "game/value_anims.h"
#include "game/key_anim_funcs.h"
#include "game/rot_anim_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/particle_globals.h"

extern "C" {

void RotAnim_Update(RotKeyAnim *rotKeyAnim, int k)
{
    void *e = KeyAnim_Advance((KeyAnim *)rotKeyAnim, (void *)k, 0x14, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)rotKeyAnim, (void *)k, 0x14);
    if (f == 0.0f)
        return;
    RotAnim_Interpolate(rotKeyAnim, &rotKeyAnim->angles, (void *)k, 0x14, e, f);
    if (rotKeyAnim->flags & 8)
        Vfpu_Vec3Add(&rotKeyAnim->angles, &rotKeyAnim->angles, &rotKeyAnim->velocity);
    if (rotKeyAnim->scale != 0.0f)
        Vfpu_Vec3Scale(&rotKeyAnim->angles, &rotKeyAnim->angles, rotKeyAnim->scale);
}
}
