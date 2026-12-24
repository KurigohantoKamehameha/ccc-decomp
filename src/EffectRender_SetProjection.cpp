#include "game/vec.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_render_funcs.h"
#include "game/psp_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void EffectRender_SetProjection(int mode)
{
    if (mode == 0) {
        Mat4A m, v;
        EffectCamera_GetProjection((Mat4 *)&m);
        sceGuSetMatrix(0, &m);
        sceGuSetMatrix(1, EffectCamera_GetView(&v));
    } else if (mode == 1) {
        Mat4A p;
        float n = 0.0f, f = 0.0f;
        Mat4A v;
        Vec3W eye, at, up;
        Vfpu_Mat4Identity(&p);
        EffectCamera_LoadNear(&n);
        EffectCamera_LoadFar(&f);
        sceVfpuOrthoMatrix(&p, 0.0f, 480.0f, 0.0f, 272.0f, n + -500.0f, f + 500.0f);
        sceGuSetMatrix(0, &p);
        Vfpu_Mat4Identity(&v);
        eye.x = 0.0f;
        eye.y = 0.0f;
        eye.z = 0.0f;
        eye.w = 0;
        at.x = 0.0f;
        at.y = 0.0f;
        at.z = 1.0f;
        at.w = 0;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        up.w = 0;
        Vfpu_Mat4LookAt(&v, &at, &eye, &up);
        sceGuSetMatrix(1, &v);
    }
}
}
