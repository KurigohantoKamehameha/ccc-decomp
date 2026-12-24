#include "game/vec.h"
#include "game/emitter_dir_anim_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/effect_globals.h"

extern "C" {
struct O {
    int a, b;
    struct Vec3 direction;
    struct Vec3 spread;
};

void EmitterDirAnim_Update(void *o, int k)
{
    char *e = (char *)KeyAnim_Advance((KeyAnim *)((O *)o), (void *)k, 0x1C, g_EffectStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)((O *)o), (void *)k, 0x1C);
    if (f == 0.0f)
        return;
    EmitterDirAnim_Interpolate((O *)o, &((O *)o)->direction, (void *)k, 0x1C, e, f);
    Vfpu_Vec2Lerp(&((O *)o)->spread, e + 0x14, e + 0x30, f);
}
}
