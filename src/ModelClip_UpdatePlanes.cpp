#include "game/vec.h"
#include "game/game_camera.h"
#include "game/camera.h"
#include "game/camera_funcs.h"
#include "game/model_clip_funcs.h"
#include "game/camera_globals.h"

extern "C" {
typedef struct D {
    Vec4 v;
    float f10;
    char p[0xC];
} D;

extern D D_08ADFAD0[5];

int ModelClip_UpdatePlanes(void)
{
    Camera *o = ((Camera *)&g_Camera->camera);
    Camera_UpdateFrustum(o);
    {
        int idx[5] = {0, 2, 3, 4, 5};
        int i;
        for (i = 0; i < 5; i++) {
            D_08ADFAD0[i].v.x = o->frustumPlanes[idx[i]].x;
            D_08ADFAD0[i].v.y = o->frustumPlanes[idx[i]].y;
            D_08ADFAD0[i].v.z = o->frustumPlanes[idx[i]].z;
            D_08ADFAD0[i].v.w = o->frustumPlanes[idx[i]].w;
            D_08ADFAD0[i].f10 = 0.0f;
        }
    }
    return 0;
}
}
