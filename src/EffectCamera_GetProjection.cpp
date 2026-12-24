#include "game/vec.h"
#include "game/game_camera.h"
#include "game/effect_camera_funcs.h"
#include "game/camera_globals.h"

extern "C" {

Mat4 *EffectCamera_GetProjection(Mat4 *out)
{
    if (out && g_Camera) {
        Mat4 *s = &(*(Mat4 *)&g_Camera->camera.projection);
        out->m[0] = s->m[0];
        out->m[1] = s->m[1];
        out->m[2] = s->m[2];
        out->m[3] = s->m[3];
        out->m[4] = s->m[4];
        out->m[5] = s->m[5];
        out->m[6] = s->m[6];
        out->m[7] = s->m[7];
        out->m[8] = s->m[8];
        out->m[9] = s->m[9];
        out->m[10] = s->m[10];
        out->m[11] = s->m[11];
        out->m[12] = s->m[12];
        out->m[13] = s->m[13];
        out->m[14] = s->m[14];
        out->m[15] = s->m[15];
        return out;
    }
    return 0;
}
}
