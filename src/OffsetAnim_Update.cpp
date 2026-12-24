#include "game/key_anim_funcs.h"
#include "game/offset_anim_funcs.h"
#include "game/particle_globals.h"

extern "C" {
struct O {
    int a;
    char b0 : 2;
    char active : 1;
    char p[3];
    float x;
    float y;
    float z;
};

void OffsetAnim_Update(void *o, int k)
{
    char *e = (char *)KeyAnim_Advance((KeyAnim *)((O *)o), (void *)k, 0x14, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)((O *)o), (void *)k, 0x14);
    if (f == 0.0f)
        return;
    OffsetAnim_Interpolate((O *)o, &((O *)o)->x, (void *)k, 0x14, e, f);
    ((O *)o)->active = ((O *)o)->x != 0.0f || ((O *)o)->y != 0.0f || ((O *)o)->z != 0.0f;
}
}
