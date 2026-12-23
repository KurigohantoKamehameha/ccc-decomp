#include "game/vec.h"
#include "game/camera.h"
typedef struct __attribute__((aligned(16))) {
    Vec4A r0, r1, r2, r3;
} Mat4V;

extern void func_08998A10(Vec4A *, Vec4A *, Vec4A *);
extern void func_08998A9C(Vec4A *, Vec4A *);
extern void func_08998A4C(Vec4A *, Vec4A *, Vec4A *);
extern void Mat4_Inverse(Mat4V *, Mat4V *);
extern void *memcpy(void *, const void *, unsigned int);
static inline Vec4A vsub(Vec4A *a, Vec4A *b) {
    Vec4A r;
    func_08998A10(&r, a, b);
    return r;
}
static inline Vec4A vnorm(Vec4A *v) {
    Vec4A r;
    func_08998A9C(&r, v);
    r.w = 0.0f;
    return r;
}
static inline void build_axes(Mat4V *m, Vec4A *xTmp, Vec4A *zAxis) {
    Vec4A *p = &m->r0;
    Vec4A *r2;
    func_08998A9C(p, xTmp);
    m->r0.w = 0.0f;
    r2 = p + 2;
    func_08998A9C(r2, zAxis);
    r2->w = 0.0f;
    func_08998A4C(p + 1, r2, p);
}
static inline void minv(Mat4V *m) {
    Mat4V r;
    Mat4_Inverse(&r, m);
    *m = r;
}
void *Camera_GetListenerMatrix(Camera *cam) {
    Vec4A t0;
    Vec4A eye;
    Vec4A at;
    Vec4A up;
    Vec4A zAxis;
    Mat4V mat;
    Vec4A xTmp;
    eye.x = cam->eye.x;
    eye.y = cam->eye.y;
    eye.z = cam->eye.z;
    eye.w = 1.0f;
    at.x = cam->target.x;
    at.y = cam->target.y;
    at.z = cam->target.z;
    at.w = 1.0f;
    up.x = cam->up.x;
    up.y = cam->up.y;
    up.z = cam->up.z;
    up.w = 1.0f;
    zAxis = vnorm((t0 = vsub(&at, &eye), &t0));
    func_08998A4C(&xTmp, &up, &zAxis);
    build_axes(&mat, &xTmp, &zAxis);
    mat.r3 = eye;
    minv(&mat);
    memcpy(((Mat4V *)&cam->listenerMatrix), &mat, 0x40);
    return ((Mat4V *)&cam->listenerMatrix);
}
