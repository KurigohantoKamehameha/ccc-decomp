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

void UvAnim_Update(void *o, int k)
{
    char *e = (char *)KeyAnim_Advance((KeyAnim *)((O *)o), (void *)k, 0x10, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)((O *)o), (void *)k, 0x10);
    if (f == 0.0f)
        return;
    Vfpu_Vec2Lerp((Vec3 *)(&((O *)o)->u), e + 8, e + 0x18, f);
    ((O *)o)->active = ((O *)o)->u != 0.0f || ((O *)o)->v != 0.0f;
}
}
