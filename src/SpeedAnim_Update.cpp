#include "game/value_anims.h"
#include "game/key_anim_funcs.h"
#include "game/speed_anim_funcs.h"
#include "game/particle_globals.h"

extern "C" {

void SpeedAnim_Update(SpeedKeyAnim *speedKeyAnim, int k)
{
    void *e = KeyAnim_Advance((KeyAnim *)speedKeyAnim, (void *)k, 0xC, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)speedKeyAnim, (void *)k, 0xC);
    if (f == 0.0f)
        return;
    SpeedAnim_Interpolate(speedKeyAnim, &speedKeyAnim->baseSpeed, (void *)k, 0xC, e, f);
    speedKeyAnim->baseSpeed *= speedKeyAnim->speed;
}
}
