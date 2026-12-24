#include "game/key_anim.h"
#include "game/emitter_pos_anim_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/effect_globals.h"

extern "C" {

void EmitterPosAnim_Update(PosKeyAnim *posKeyAnim, int k)
{
    void *e = KeyAnim_Advance((KeyAnim *)posKeyAnim, (void *)k, 0x14, g_EffectStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)posKeyAnim, (void *)k, 0x14);
    if (f == 0.0f)
        return;
    EmitterPosAnim_Interpolate(posKeyAnim, ((char *)&posKeyAnim->position), (void *)k, 0x14, e, f);
}
}
