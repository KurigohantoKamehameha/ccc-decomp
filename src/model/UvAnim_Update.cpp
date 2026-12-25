#include "game/key_anim_funcs.h"
#include "game/uv_anim_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/particle_globals.h"

extern "C" {
struct O {
    int a;
    char b0 : 2;
    char active : 1;
    char p[3];
    float u;
    float v;
};

void UvAnim_Update(void *anim, int keys)
{
    char *key = (char *)KeyAnim_Advance((KeyAnim *)((O *)anim), (void *)keys, 0x10, g_ParticleStep);
    float ratio;
    if (!key)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)((O *)anim), (void *)keys, 0x10);
    if (ratio == 0.0f)
        return;
    Vfpu_Vec2Lerp((Vec3 *)(&((O *)anim)->u), key + 8, key + 0x18, ratio);
    ((O *)anim)->active = ((O *)anim)->u != 0.0f || ((O *)anim)->v != 0.0f;
}
}
