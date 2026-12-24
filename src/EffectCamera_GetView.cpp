#include "game/camera_funcs.h"
#include "game/effect_camera_funcs.h"
#include "game/camera_globals.h"

struct S2;
struct S1;

struct S2 {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
    float m30;
    float m31;
    float m32;
    float m33;
};

struct S1 {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
    float m30;
    float m31;
    float m32;
    float m33;
};

void *EffectCamera_GetView(void *p0)
{
    if (((S2 *)p0) == 0) {
        return 0;
    }
    if ((*(int *)&g_Camera) == 0) {
        return 0;
    }
    S1 *r0 = (S1 *)Camera_GetView((Camera *)((*(int *)&g_Camera) + 80));
    ((S2 *)p0)->m00 = r0->m00;
    ((S2 *)p0)->m01 = r0->m01;
    ((S2 *)p0)->m02 = r0->m02;
    ((S2 *)p0)->m03 = r0->m03;
    ((S2 *)p0)->m10 = r0->m10;
    ((S2 *)p0)->m11 = r0->m11;
    ((S2 *)p0)->m12 = r0->m12;
    ((S2 *)p0)->m13 = r0->m13;
    ((S2 *)p0)->m20 = r0->m20;
    ((S2 *)p0)->m21 = r0->m21;
    ((S2 *)p0)->m22 = r0->m22;
    ((S2 *)p0)->m23 = r0->m23;
    ((S2 *)p0)->m30 = r0->m30;
    ((S2 *)p0)->m31 = r0->m31;
    ((S2 *)p0)->m32 = r0->m32;
    ((S2 *)p0)->m33 = r0->m33;
    return ((S2 *)p0);
}
