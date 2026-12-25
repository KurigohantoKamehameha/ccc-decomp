#include "game/effect_camera_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/effect_context_globals.h"
#include "game/effect_view.h"
#include "game/force_anim_globals.h"
#include "game/math_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void EffectContext_SetEffect(int p0)
{
    g_EffectContext.effect = p0;
}

struct G {
    char pad[0x100];
    char *p;
    char pad2[0xC];
    char a[0x40];
    char b[4];
};

void EffectContext_UpdateInverse(void)
{
    Vfpu_Mat4InverseRigid((Mat4A *)((G *)&g_EffectContext)->a, (Mat4A *)(((G *)&g_EffectContext)->p + 0x10));
}

void EffectContext_UpdateWorldView(void)
{
    char buf[0x40];
    void *r = EffectCamera_GetView(buf);
    Vfpu_Mat4Mul(((G *)&g_EffectContext)->b, r, ((G *)&g_EffectContext)->p + 0x10);
}

void EffectContext_BeginUpdateStub(void)
{
}

void EffectContext_Init(void)
{
    Mat4 *m = ((Mat4 *)&g_EffectContext);
    Mat4 *a, *b;
    Vfpu_Mat4Identity(&m[0]);
    Vfpu_Mat4Identity(&m[1]);
    a = &m[2];
    Vfpu_Mat4Identity(a);
    b = &m[3];
    Vfpu_Mat4Identity(b);
    sceVfpuMatrix4RotX(a, a, Math_DegToRad(-90.0f));
    sceVfpuMatrix4RotY(b, b, Math_DegToRad(90.0f));
}

void EffectContext_BeginUpdate(Effect *effect)
{
    EffectContext_SetEffect((int)effect);
    EffectContext_UpdateInverse();
    EffectContext_BeginUpdateStub();
}

void EffectContext_BeginDraw(Effect *effect)
{
    EffectContext_SetEffect((int)effect);
    EffectContext_UpdateWorldView();
}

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
        sceVfpuMatrix4RotY(&((View *)&g_EffectContext)->rot, &((View *)&g_EffectContext)->rot,
            -sceVfpuScalarAtan(dir.z / dir.x) - D_08A1F750 * 0.5f);
    } else if (dir.x < 0.0f) {
        sceVfpuMatrix4RotY(&((View *)&g_EffectContext)->rot, &((View *)&g_EffectContext)->rot,
            D_08A1F750 * 0.5f - sceVfpuScalarAtan(dir.z / dir.x));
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

bool EffectContext_IsOutsideView(float x, float y, float z, float r)
{
    Vec3 p;
    Vec3 n;
    float d;
    p.x = x;
    p.y = y;
    p.z = z;
    d = r - z;
    if (d < g_EffectContext.distance)
        return true;
    if (!(d <= g_EffectContext.depth))
        return true;
    n = g_EffectContext.corners[0];
    Vfpu_Vec3Normalize(&n, &n);
    if (Vfpu_Vec3Dot(&n, &p) < -r)
        return true;
    n = g_EffectContext.corners[1];
    Vfpu_Vec3Normalize(&n, &n);
    if (Vfpu_Vec3Dot(&n, &p) < -r)
        return true;
    n = g_EffectContext.corners[2];
    Vfpu_Vec3Normalize(&n, &n);
    if (Vfpu_Vec3Dot(&n, &p) < -r)
        return true;
    n = g_EffectContext.corners[3];
    Vfpu_Vec3Normalize(&n, &n);
    if (Vfpu_Vec3Dot(&n, &p) < -r)
        return true;
    return false;
}

void EffectContext_ClearCounters(void)
{
    g_EffectContext.counterA = 0;
    g_EffectContext.counterB = 0;
    g_EffectContext.counterC = 0;
}

void *EffectContext_GetInverseView(void)
{
    return ((char *)&g_EffectContext);
}

void *EffectContext_GetWorldView(void)
{
    return (((unsigned char *)&g_EffectContext)) + 0x40;
}

void *EffectContext_GetRotX(void)
{
    return 0x80 + (((unsigned char *)&g_EffectContext));
}

void *EffectContext_GetRotY(void)
{
    return (((char *)&g_EffectContext)) - -0xC0;
}

int EffectContext_GetEffect(void)
{
    return g_EffectContext.effect;
}
