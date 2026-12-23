#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

typedef struct {
    int f00;
    int x;
    int y;
    int w;
    int h;
} Cam;
extern void *memcpy(void *, const void *, unsigned int);
extern void func_08998BD4(Vec4A *, Mat44A *, Vec4A *);
static inline void xform(Vec3 *v, Mat44A *m) {
    Vec4A out, in;
    in.x = v->x;
    in.y = v->y;
    in.z = v->z;
    in.w = 1.0f;
    func_08998BD4(&out, m, &in);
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
Vec3 *Camera_Project(Cam *cam, Vec3 *dst, Vec3 *src) {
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
    m.m[0][0] = cam->w * 0.5f;
    m.m[1][1] = -cam->h * 0.5f;
    m.m[3][0] = cam->w * 0.5f;
    m.m[3][1] = cam->h * 0.5f;
    xform(&v, &m);
    dst->x = v.x + cam->x;
    dst->y = v.y + cam->y;
    dst->z = v.z;
    return dst;
}
