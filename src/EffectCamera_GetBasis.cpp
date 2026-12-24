#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern "C" {
struct Cam {
    char pad0[0x330];
    struct Vec3 pos;
    int pad33C;
    struct Vec3 target;
    int pad34C;
    struct Vec3 up;
};
extern struct Cam *g_Camera;
void Vfpu_Vec3Cross(struct Vec3 *, void *, void *);

struct Mat44 *EffectCamera_GetBasis(struct Mat44 *a0)
{
    struct Vec3 tmp;
    struct Vec4A target;
    struct Vec4A pos;
    struct Vec4A up;
    struct Vec3 zaxis;
    struct Vec3 yaxis;
    struct Vec3 xaxis;
    struct Vec4A diff;
    struct Cam *cam;
    if (!a0)
        return 0;
    cam = g_Camera;
    if (!cam)
        return 0;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    target.w = 1.0f;
    tmp.x = cam->target.x;
    tmp.y = cam->target.y;
    tmp.z = cam->target.z;
    target.x = tmp.x;
    tmp.x = cam->target.x;
    tmp.y = cam->target.y;
    tmp.z = cam->target.z;
    target.y = tmp.y;
    tmp.x = cam->target.x;
    tmp.y = cam->target.y;
    tmp.z = cam->target.z;
    target.z = tmp.z;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    pos.w = 1.0f;
    tmp.x = cam->pos.x;
    tmp.y = cam->pos.y;
    tmp.z = cam->pos.z;
    pos.x = tmp.x;
    tmp.x = cam->pos.x;
    tmp.y = cam->pos.y;
    tmp.z = cam->pos.z;
    pos.y = tmp.y;
    tmp.x = cam->pos.x;
    tmp.y = cam->pos.y;
    tmp.z = cam->pos.z;
    pos.z = tmp.z;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 0.0f;
    up.w = 1.0f;
    tmp.x = cam->up.x;
    tmp.y = cam->up.y;
    tmp.z = cam->up.z;
    up.x = tmp.x;
    tmp.x = cam->up.x;
    tmp.y = cam->up.y;
    tmp.z = cam->up.z;
    up.y = tmp.y;
    tmp.x = cam->up.x;
    tmp.y = cam->up.y;
    tmp.z = cam->up.z;
    up.z = tmp.z;
    Vfpu_Vec3Sub(&diff, &cam->pos, &cam->target);
    {
        struct Vec3 *pt = &tmp;
        tmp.x = diff.x;
        tmp.y = diff.y;
        tmp.z = diff.z;
        zaxis = *pt;
    }
    Vfpu_Vec3Sub(&zaxis, &target, &pos);
    Vfpu_Vec3Normalize(&zaxis, &zaxis);
    Vfpu_Vec3Cross(&xaxis, &up, &zaxis);
    Vfpu_Vec3Normalize(&xaxis, &xaxis);
    Vfpu_Vec3Cross(&yaxis, &zaxis, &xaxis);
    Vfpu_Vec3Normalize(&yaxis, &yaxis);
    a0->m[0][0] = xaxis.x;
    a0->m[0][1] = xaxis.y;
    a0->m[0][2] = xaxis.z;
    a0->m[0][3] = 0.0f;
    a0->m[1][0] = yaxis.x;
    a0->m[1][1] = yaxis.y;
    a0->m[1][2] = yaxis.z;
    a0->m[1][3] = 0.0f;
    a0->m[2][0] = zaxis.x;
    a0->m[2][1] = zaxis.y;
    a0->m[2][2] = zaxis.z;
    a0->m[2][3] = 0.0f;
    a0->m[3][0] = target.x;
    a0->m[3][1] = target.y;
    a0->m[3][2] = target.z;
    a0->m[3][3] = 1.0f;
    return a0;
}
}
