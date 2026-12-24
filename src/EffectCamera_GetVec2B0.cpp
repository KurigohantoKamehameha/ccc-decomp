#include "game/vec.h"
#include "game/game_camera.h"

extern "C" {
extern GameCamera *g_Camera;

struct Vec4 *EffectCamera_GetVec2B0(struct Vec4 *out)
{
    if (out && g_Camera) {
        struct Vec4 *s = &(*(Vec4 *)&g_Camera->camera.viewportX);
        out->x = s->x;
        out->y = s->y;
        out->z = s->z;
        out->w = s->w;
        return out;
    }
    return 0;
}
}
