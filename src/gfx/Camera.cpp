#include "game/camera.h"
#include "game/camera_funcs.h"
#include "game/frustum_funcs.h"
#include "game/gfx_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/psp_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern void Mat4_Inverse(Mat4 *, Mat4 *);
}

Camera *Camera_Ctor(Camera *c)
{
    c->dirty = 0;
    c->left = 0;
    c->top = 0;
    {
        char *p = c->f290;
        char *q = c->f2A0;
        c->f2B0 = 0.0f;
        c->f2B4 = 0.0f;
        memset(p, 0, 0x10);
        memset(q, 0, 0x10);
    }
    c->f2C0 = c->f2C4 = c->f2C8 = 1.0f;
    c->roll = 0.0f;
    c->width = 480;
    c->height = 272;
    Camera_SetFov(c, 0.7853982f);
    c->offsetX = c->offsetY = 0.0f;
    c->originWidth = c->originHeight = 0.0f;
    return c;
}

void Camera_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void Camera_SetWidth(Camera *c, int v)
{
    c->width = v;
    c->dirty |= 1;
}

void Camera_SetHeight(Camera *c, int v)
{
    c->height = v;
    c->dirty |= 1;
}

void Camera_SetFov(Camera *c, float v)
{
    c->fov = v;
    c->dirty |= 1;
}

void Camera_SetNear(Camera *c, float v)
{
    c->zNear = v;
    c->dirty |= 1;
}

float Camera_GetNear(Camera *c)
{
    return c->zNear;
}

void Camera_SetFar(Camera *c, float v)
{
    c->zFar = v;
    c->dirty |= 1;
}

float Camera_GetFar(Camera *c)
{
    return c->zFar;
}

float *Camera_GetProjection(Camera *c)
{
    if (c->dirty & 1) {
        Camera_BuildProjection(c);
        c->dirty = (c->dirty & ~1) | 0x40;
    }
    return c->projection;
}

void Camera_BuildProjection(Camera *c)
{
    float m[16];
    sceVfpuPerspectiveMatrix(m, c->fov, (float)c->width / (float)c->height, c->zNear, c->zFar);
    memcpy(c->projection, m, 0x40);
}

void Camera_SetEye(Camera *c, const Vec3W *v)
{
    c->eye = *v;
    c->dirty |= 2;
}

void Camera_SetTarget(Camera *c, const Vec3W *v)
{
    c->target = *v;
    c->dirty |= 2;
}

void Camera_SetUp(Camera *c, const Vec3W *v)
{
    c->up = *v;
    c->dirty |= 2;
}

void *Camera_GetView(Camera *c)
{
    if (c->dirty & 2) {
        Camera_BuildView(c);
        c->dirty = (c->dirty & ~2) | 0x44;
    }
    return c->view;
}

void Camera_BuildView(Camera *c)
{
    Vec4 eye, at, up;
    float m[16];
    eye.x = c->eye.x;
    eye.y = c->eye.y;
    eye.z = c->eye.z;
    eye.w = 1.0f;
    at.x = c->target.x;
    at.y = c->target.y;
    at.z = c->target.z;
    at.w = 1.0f;
    up.x = c->up.x;
    up.y = c->up.y;
    up.z = c->up.z;
    up.w = 1.0f;
    Vfpu_Mat4LookAt(m, &eye, &at, &up);
    sceVfpuMatrix4RotZ(m, m, c->roll * 0.017453292f);
    memcpy(c->view, m, 0x40);
}

float Camera_GetYaw(Camera *c)
{
    Camera_GetView(c);
    return sceVfpuScalarAtan2(c->view[8], c->view[10]);
}

Mat4 *Camera_GetInverseRotation(Camera *c)
{
    Camera_GetView(c);
    if (c->dirty & 4) {
        Mat4 t;
        memcpy(&c->inverseRotation, c->view, sizeof(Mat4));
        c->inverseRotation.m[12] = 0.0f;
        c->inverseRotation.m[13] = 0.0f;
        c->inverseRotation.m[14] = 0.0f;
        Mat4_Inverse(&t, &c->inverseRotation);
        c->inverseRotation = t;
        c->dirty &= ~4;
    }
    return &c->inverseRotation;
}

typedef struct __attribute__((aligned(16))) Mat4V {
    Vec4A r0, r1, r2, r3;
} Mat4V;

static inline Vec4A vsub(Vec4A *a, Vec4A *b)
{
    Vec4A r;
    Vfpu_Vec4Sub(&r, a, b);
    return r;
}

static inline Vec4A vnorm(Vec4A *v)
{
    Vec4A r;
    Vfpu_Vec4Normalize3(&r, v);
    r.w = 0.0f;
    return r;
}

static inline void build_axes(Mat4V *m, Vec4A *xTmp, Vec4A *zAxis)
{
    Vec4A *p = &m->r0;
    Vec4A *r2;
    Vfpu_Vec4Normalize3(p, xTmp);
    m->r0.w = 0.0f;
    r2 = p + 2;
    Vfpu_Vec4Normalize3(r2, zAxis);
    r2->w = 0.0f;
    Vfpu_Vec4Cross(p + 1, r2, p);
}

static inline void minv(Mat4V *m)
{
    Mat4V r;
    Mat4_Inverse((Mat4 *)&r, (Mat4 *)m);
    *m = r;
}

void *Camera_GetListenerMatrix(Camera *cam)
{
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
    Vfpu_Vec4Cross(&xTmp, &up, &zAxis);
    build_axes(&mat, &xTmp, &zAxis);
    mat.r3 = eye;
    minv(&mat);
    memcpy(((Mat4V *)&cam->listenerMatrix), &mat, 0x40);
    return ((Mat4V *)&cam->listenerMatrix);
}

void Camera_ApplyViewport(Camera *c)
{
    int dx, dy;
    Gfx_SetProjectionMatrix(Camera_GetProjection(c));
    Gfx_SetViewMatrix((const float *)Camera_GetView(c));
    dx = (c->width == 480) ? 0 : (c->width >> 1);
    dy = (c->height == 272) ? 0 : (c->height >> 1);
    {
        float ox = c->offsetX;
        float oy = c->offsetY;
        float ow = c->originWidth;
        float oh = c->originHeight;
        sceGuViewport((int)((float)(c->left - dx + 2048) + ox), (int)((float)(c->top - dy + 2048) + oy),
            (int)((float)c->width + ow), (int)((float)c->height + oh));
    }
    c->viewportX = (float)(c->left - dx + 2048);
    c->viewportY = (float)(c->top - dy + 2048);
    c->viewportWidth = (float)c->width;
    c->viewportHeight = (float)c->height;
    if (c->dirty & 8) {
        sceGuClear(6);
    }
}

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

int Camera_TestSphere(Camera *o, void *a, float t)
{
    void *b = a;
    Camera_UpdateFrustum(o);
    return Frustum_TestSphere((Vec3 *)b, (Plane *)&o->frustumPlanes, ((char *)&o->frustumCorners), 1, t);
}

void Camera_ApplyView(void *c)
{
    Gfx_SetViewMatrix((const float *)Camera_GetView((Camera *)c));
}

void Camera_ApplyProjection(void *c)
{
    Gfx_SetProjectionMatrix(Camera_GetProjection((Camera *)c));
}
