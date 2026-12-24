#include "game/vec.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/force_anim_globals.h"
#include "game/effect_context_globals.h"

extern "C" {
typedef struct __attribute__((aligned(16))) M4 {
    Vec4A r[4];
} M4;

typedef struct View {
    M4 view;
    M4 rot;
    char pad80[0x190 - 0x80];
    float dist;
    float depth;
    Vec3 corner[4];
} View;

void EffectContext_UpdateFrustum(void)
{
    M4 m;
    Vec3 eye;
    Vec3 at;
    Vec3 dir;
    Vec4A vp;
    Vec3 c[4];
    float aspect;
    float h;
    float w;
    int i;
    EffectCamera_GetView(&m);
    Vfpu_Mat4InverseRigid((Mat4A *)&((View *)&g_EffectContext)->view, (Mat4A *)&m);
    ((View *)&g_EffectContext)->view.r[3].x = 0.0f;
    ((View *)&g_EffectContext)->view.r[3].y = 0.0f;
    ((View *)&g_EffectContext)->view.r[3].z = 0.0f;
    ((View *)&g_EffectContext)->view.r[3].w = 1.0f;
    EffectCamera_GetEye(&eye);
    EffectCamera_GetTarget(&at);
    Vfpu_Vec3Sub(&dir, &at, &eye);
    Vfpu_Mat4Identity(&((View *)&g_EffectContext)->rot);
    if (dir.x > 0.0f) {
        sceVfpuMatrix4RotY(
            &((View *)&g_EffectContext)->rot, &((View *)&g_EffectContext)->rot, -sceVfpuScalarAtan(dir.z / dir.x) - D_08A1F750 * 0.5f);
    } else if (dir.x < 0.0f) {
        sceVfpuMatrix4RotY(
            &((View *)&g_EffectContext)->rot, &((View *)&g_EffectContext)->rot, D_08A1F750 * 0.5f - sceVfpuScalarAtan(dir.z / dir.x));
    }
    ((View *)&g_EffectContext)->rot.r[3].x = 0.0f;
    ((View *)&g_EffectContext)->rot.r[3].y = 0.0f;
    ((View *)&g_EffectContext)->rot.r[3].z = 0.0f;
    ((View *)&g_EffectContext)->rot.r[3].w = 1.0f;
    ((View *)&g_EffectContext)->dist = EffectCamera_GetNear();
    ((View *)&g_EffectContext)->depth = 100.0f;
    EffectCamera_GetVec2B0((Vec4 *)&vp);
    aspect = vp.z / vp.w;
    h = Vfpu_Tanf(EffectCamera_GetFov() * 1.5f * 0.5f) * 100.0f;
    w = -(h / aspect);
    h = -h;
    Vfpu_Vec3Set(&c[0], ((View *)&g_EffectContext)->dist, 0.0f, h);
    Vfpu_Vec3Set(&c[1], -((View *)&g_EffectContext)->dist, 0.0f, h);
    Vfpu_Vec3Set(&c[2], 0.0f, -((View *)&g_EffectContext)->dist, w);
    Vfpu_Vec3Set(&c[3], 0.0f, ((View *)&g_EffectContext)->dist, w);
    for (i = 0; i < 4; i++)
        Vfpu_Vec3Set(&((View *)&g_EffectContext)->corner[i], c[i].x, c[i].y, c[i].z);
}
}
