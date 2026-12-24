#include "game/vec.h"
#include "game/value_anims.h"
#include "game/key_anim_funcs.h"
#include "game/scale_anim_funcs.h"
#include "game/scale_keys_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/particle_globals.h"

extern "C" {

void ScaleAnim_Update(ScaleKeyAnim *scaleKeyAnim, int k)
{
    void *e = KeyAnim_Advance((KeyAnim *)scaleKeyAnim, (void *)k, 0x14, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)scaleKeyAnim, (void *)k, 0x14);
    if (f == 0.0f)
        return;
    ScaleAnim_Interpolate(scaleKeyAnim, &scaleKeyAnim->baseScale, (void *)k, 0x14, e, f);
    if (scaleKeyAnim->flags & 8)
        Vfpu_Vec3Mul(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, &scaleKeyAnim->scale);
    if (scaleKeyAnim->flags & 4)
        Vfpu_Vec3Scale(&scaleKeyAnim->baseScale, &scaleKeyAnim->baseScale, ScaleKeys_GetScale((char *)k));
}
}
