#include "game/camera.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern "C" {
extern void *memcpy(void *, const void *, unsigned int);
extern void Vfpu_Mat4TransformVec4(Vec4A *, Mat44A *, Vec4A *);

static inline void xform(Vec3 *v, Mat44A *m)
{
    Vec4A out, in;
    in.x = v->x;
    in.y = v->y;
    in.z = v->z;
    in.w = 1.0f;
    Vfpu_Mat4TransformVec4(&out, m, &in);
    if (out.w != 0.0f) {
        v->x = out.x / out.w;
        v->y = out.y / out.w;
        v->z = out.z / out.w;
    } else {
        v->x = out.x;
        v->y = out.y;
        v->z = out.z;
    }
}

Vec3 *Camera_Project(Camera *cam, Vec3 *dst, Vec3 *src)
{
    Mat44A m;
    Vec3 v;
    Vec3 *pv = &v;
    v.x = src->x;
    v.y = src->y;
    v.z = src->z;
    memcpy(&m, Camera_GetView(cam), 0x40);
    xform(&v, &m);
    memcpy(&m, Camera_GetProjection(cam), 0x40);
    xform(&v, &m);
    Vfpu_Mat4Identity(&m);
    m.m[0][0] = cam->width * 0.5f;
    m.m[1][1] = -cam->height * 0.5f;
    m.m[3][0] = cam->width * 0.5f;
    m.m[3][1] = cam->height * 0.5f;
    xform(&v, &m);
    dst->x = v.x + cam->left;
    dst->y = v.y + cam->top;
    dst->z = v.z;
    return dst;
}
}
