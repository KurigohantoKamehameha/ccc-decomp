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

Camera *Camera_Ctor(Camera *camera)
{
    camera->dirty = 0;
    camera->left = 0;
    camera->top = 0;
    {
        char *p = camera->f290;
        char *q = camera->f2A0;
        camera->f2B0 = 0.0f;
        camera->f2B4 = 0.0f;
        memset(p, 0, 0x10);
        memset(q, 0, 0x10);
    }
    camera->f2C0 = camera->f2C4 = camera->f2C8 = 1.0f;
    camera->roll = 0.0f;
    camera->width = 480;
    camera->height = 272;
    Camera_SetFov(camera, 0.7853982f);
    camera->offsetX = camera->offsetY = 0.0f;
    camera->originWidth = camera->originHeight = 0.0f;
    return camera;
}

void Camera_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void Camera_SetWidth(Camera *camera, int v)
{
    camera->width = v;
    camera->dirty |= 1;
}

void Camera_SetHeight(Camera *camera, int v)
{
    camera->height = v;
    camera->dirty |= 1;
}

void Camera_SetFov(Camera *camera, float v)
{
    camera->fov = v;
    camera->dirty |= 1;
}

void Camera_SetNear(Camera *camera, float v)
{
    camera->zNear = v;
    camera->dirty |= 1;
}

float Camera_GetNear(Camera *camera)
{
    return camera->zNear;
}

void Camera_SetFar(Camera *camera, float v)
{
    camera->zFar = v;
    camera->dirty |= 1;
}

float Camera_GetFar(Camera *camera)
{
    return camera->zFar;
}

float *Camera_GetProjection(Camera *camera)
{
    if (camera->dirty & 1) {
        Camera_BuildProjection(camera);
        camera->dirty = (camera->dirty & ~1) | 0x40;
    }
    return camera->projection;
}

void Camera_BuildProjection(Camera *camera)
{
    float m[16];
    sceVfpuPerspectiveMatrix(m, camera->fov, (float)camera->width / (float)camera->height, camera->zNear, camera->zFar);
    memcpy(camera->projection, m, 0x40);
}

void Camera_SetEye(Camera *camera, const Vec3W *v)
{
    camera->eye = *v;
    camera->dirty |= 2;
}

void Camera_SetTarget(Camera *camera, const Vec3W *v)
{
    camera->target = *v;
    camera->dirty |= 2;
}

void Camera_SetUp(Camera *camera, const Vec3W *v)
{
    camera->up = *v;
    camera->dirty |= 2;
}

void *Camera_GetView(Camera *camera)
{
    if (camera->dirty & 2) {
        Camera_BuildView(camera);
        camera->dirty = (camera->dirty & ~2) | 0x44;
    }
    return camera->view;
}

void Camera_BuildView(Camera *camera)
{
    Vec4 eye, at, up;
    float m[16];
    eye.x = camera->eye.x;
    eye.y = camera->eye.y;
    eye.z = camera->eye.z;
    eye.w = 1.0f;
    at.x = camera->target.x;
    at.y = camera->target.y;
    at.z = camera->target.z;
    at.w = 1.0f;
    up.x = camera->up.x;
    up.y = camera->up.y;
    up.z = camera->up.z;
    up.w = 1.0f;
    Vfpu_Mat4LookAt(m, &eye, &at, &up);
    sceVfpuMatrix4RotZ(m, m, camera->roll * 0.017453292f);
    memcpy(camera->view, m, 0x40);
}

float Camera_GetYaw(Camera *camera)
{
    Camera_GetView(camera);
    return sceVfpuScalarAtan2(camera->view[8], camera->view[10]);
}

Mat4 *Camera_GetInverseRotation(Camera *camera)
{
    Camera_GetView(camera);
    if (camera->dirty & 4) {
        Mat4 t;
        memcpy(&camera->inverseRotation, camera->view, sizeof(Mat4));
        camera->inverseRotation.m[12] = 0.0f;
        camera->inverseRotation.m[13] = 0.0f;
        camera->inverseRotation.m[14] = 0.0f;
        Mat4_Inverse(&t, &camera->inverseRotation);
        camera->inverseRotation = t;
        camera->dirty &= ~4;
    }
    return &camera->inverseRotation;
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

void Camera_ApplyViewport(Camera *camera)
{
    int dx, dy;
    Gfx_SetProjectionMatrix(Camera_GetProjection(camera));
    Gfx_SetViewMatrix((const float *)Camera_GetView(camera));
    dx = (camera->width == 480) ? 0 : (camera->width >> 1);
    dy = (camera->height == 272) ? 0 : (camera->height >> 1);
    {
        float ox = camera->offsetX;
        float oy = camera->offsetY;
        float ow = camera->originWidth;
        float oh = camera->originHeight;
        sceGuViewport((int)((float)(camera->left - dx + 2048) + ox), (int)((float)(camera->top - dy + 2048) + oy),
            (int)((float)camera->width + ow), (int)((float)camera->height + oh));
    }
    camera->viewportX = (float)(camera->left - dx + 2048);
    camera->viewportY = (float)(camera->top - dy + 2048);
    camera->viewportWidth = (float)camera->width;
    camera->viewportHeight = (float)camera->height;
    if (camera->dirty & 8) {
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

int Camera_TestSphere(Camera *camera, void *a, float t)
{
    void *b = a;
    Camera_UpdateFrustum(camera);
    return Frustum_TestSphere((Vec3 *)b, (Plane *)&camera->frustumPlanes, ((char *)&camera->frustumCorners), 1, t);
}

void Camera_ApplyView(void *c)
{
    Gfx_SetViewMatrix((const float *)Camera_GetView((Camera *)c));
}

void Camera_ApplyProjection(void *c)
{
    Gfx_SetProjectionMatrix(Camera_GetProjection((Camera *)c));
}
