#include "game/camera.h"
#include "game/camera_funcs.h"
#include "game/frustum_funcs.h"
#include "game/gfx_funcs.h"
#include "game/libc_funcs.h"
#include "game/mat4_funcs.h"
#include "game/mem_funcs.h"
#include "game/plane_funcs.h"
#include "game/psp_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/gu.h"
#ifdef CCC_PORT
#include "wide.h"
#endif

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

void Camera_Dtor(void *camera, int flag)
{
    if (camera && (flag & 1))
        Mem_Free(camera);
}

void Camera_SetWidth(Camera *camera, int width)
{
    camera->width = width;
    camera->dirty |= 1;
}

void Camera_SetHeight(Camera *camera, int height)
{
    camera->height = height;
    camera->dirty |= 1;
}

void Camera_SetFov(Camera *camera, float fov)
{
    camera->fov = fov;
    camera->dirty |= 1;
}

void Camera_SetNear(Camera *camera, float zNear)
{
    camera->zNear = zNear;
    camera->dirty |= 1;
}

float Camera_GetNear(Camera *camera)
{
    return camera->zNear;
}

void Camera_SetFar(Camera *camera, float zFar)
{
    camera->zFar = zFar;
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
    float matrix[16];
    sceVfpuPerspectiveMatrix(
        matrix, camera->fov, (float)camera->width / (float)camera->height, camera->zNear, camera->zFar);
    memcpy(camera->projection, matrix, 0x40);
}

void Camera_SetEye(Camera *camera, const Vec3W *eye)
{
    camera->eye = *eye;
    camera->dirty |= 2;
}

void Camera_SetTarget(Camera *camera, const Vec3W *target)
{
    camera->target = *target;
    camera->dirty |= 2;
}

void Camera_SetUp(Camera *camera, const Vec3W *up)
{
    camera->up = *up;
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
    float matrix[16];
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
    Vfpu_Mat4LookAt(matrix, &eye, &at, &up);
    sceVfpuMatrix4RotZ(matrix, matrix, camera->roll * 0.017453292f);
    memcpy(camera->view, matrix, 0x40);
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
        memcpy(&camera->inverseRotation, camera->view, sizeof(Mat4));
        camera->inverseRotation.m[12] = 0.0f;
        camera->inverseRotation.m[13] = 0.0f;
        camera->inverseRotation.m[14] = 0.0f;
        camera->inverseRotation = Mat4_Inverse(&camera->inverseRotation);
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

union CameraAxes {
    Mat4V axes;
    Mat4 matrix;
};

static inline void Invert(Mat4 *matrix)
{
    *matrix = Mat4_Inverse(matrix);
}

void *Camera_GetListenerMatrix(Camera *camera)
{
    Vec4A diff;
    Vec4A eye;
    Vec4A at;
    Vec4A up;
    Vec4A zAxis;
    CameraAxes mat;
    Vec4A xTmp;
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
    zAxis = vnorm((diff = vsub(&at, &eye), &diff));
    Vfpu_Vec4Cross(&xTmp, &up, &zAxis);
    build_axes(&mat.axes, &xTmp, &zAxis);
    mat.axes.r3 = eye;
    Invert(&mat.matrix);
    memcpy(((Mat4V *)&camera->listenerMatrix), &mat, 0x40);
    return ((Mat4V *)&camera->listenerMatrix);
}

void Camera_ApplyViewport(Camera *camera)
{
    int dx, dy;
    Gfx_SetProjectionMatrix(Camera_GetProjection(camera));
    Gfx_SetViewMatrix((const float *)Camera_GetView(camera));
    dx = (camera->width == 480) ? 0 : (camera->width >> 1);
    dy = (camera->height == 272) ? 0 : (camera->height >> 1);
    {
        float offsetX = camera->offsetX;
        float offsetY = camera->offsetY;
        float originWidth = camera->originWidth;
        float originHeight = camera->originHeight;
        sceGuViewport((int)((float)(camera->left - dx + 2048) + offsetX),
            (int)((float)(camera->top - dy + 2048) + offsetY), (int)((float)camera->width + originWidth),
            (int)((float)camera->height + originHeight));
    }
    camera->viewportX = (float)(camera->left - dx + 2048);
    camera->viewportY = (float)(camera->top - dy + 2048);
    camera->viewportWidth = (float)camera->width;
    camera->viewportHeight = (float)camera->height;
    if (camera->dirty & 8) {
        sceGuClear(GU_CLEAR_STENCIL | GU_CLEAR_DEPTH);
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

Vec3 *Camera_Project(Camera *camera, Vec3 *dst, Vec3 *src)
{
    Mat44A matrix;
    Vec3 pos;
    Vec3 *pv = &pos;
    pos.x = src->x;
    pos.y = src->y;
    pos.z = src->z;
    memcpy(&matrix, Camera_GetView(camera), 0x40);
    xform(&pos, &matrix);
    memcpy(&matrix, Camera_GetProjection(camera), 0x40);
    xform(&pos, &matrix);
    Vfpu_Mat4Identity(&matrix);
    matrix.m[0][0] = camera->width * 0.5f;
    matrix.m[1][1] = -camera->height * 0.5f;
    matrix.m[3][0] = camera->width * 0.5f;
    matrix.m[3][1] = camera->height * 0.5f;
    xform(&pos, &matrix);
    dst->x = pos.x + camera->left;
    dst->y = pos.y + camera->top;
    dst->z = pos.z;
    return dst;
}

int Camera_TestSphere(Camera *camera, void *center, float radius)
{
    void *b = center;
    Camera_UpdateFrustum(camera);
    return Frustum_TestSphere((Vec3 *)b, (Plane *)&camera->frustumPlanes, ((char *)&camera->frustumCorners), 1, radius);
}

void Camera_ApplyView(void *camera)
{
    Gfx_SetViewMatrix((const float *)Camera_GetView((Camera *)camera));
}

void Camera_ApplyProjection(void *camera)
{
    Gfx_SetProjectionMatrix(Camera_GetProjection((Camera *)camera));
}

static inline void SetCorner(Vec3WA &out, float x, float y, float z)
{
    out.x = x;
    out.y = y;
    out.z = z;
}

static inline void ProjectCorner(Vec3WA &out, Mat4 *matrix, const Vec3WA &input)
{
    Vec4A transformed, i;
    i.x = input.x;
    i.y = input.y;
    i.z = input.z;
    i.w = 1.0f;
    Vfpu_Mat4TransformVec4(&transformed, matrix, &i);
    if (transformed.w != 0.0f) {
        out.x = transformed.x / transformed.w;
        out.y = transformed.y / transformed.w;
        out.z = transformed.z / transformed.w;
    } else {
        out.x = transformed.x;
        out.y = transformed.y;
        out.z = transformed.z;
    }
}

void Camera_UpdateFrustum(Camera *camera)
{
#ifdef CCC_PORT
    float wideX, wideY;
    Wide_GetDrawnView(&wideX, &wideY);
    if (!(camera->dirty & 0x40) && !Wide_HasChanged())
        return;
#else
    if (!(camera->dirty & 0x40))
        return;
#endif
    Mat4 m;
    Vec3WA t;
    Vec3WA *pt = &t;
    Mat4 pr = *(Mat4 *)Camera_GetProjection(camera);
    Mat4 vw = *(Mat4 *)Camera_GetView(camera);
    Vfpu_Mat4Mul(&m, &pr, &vw);
    m = Mat4_Inverse(&m);
    SetCorner(t, -1.0f, -1.0f, 0.0f);
    *(Vec3WA *)&camera->frustumCorners[0] = t;
    SetCorner(t, 1.0f, -1.0f, 0.0f);
    *(Vec3WA *)&camera->frustumCorners[1] = t;
    SetCorner(t, -1.0f, 1.0f, 0.0f);
    *(Vec3WA *)&camera->frustumCorners[2] = t;
    SetCorner(t, 1.0f, 1.0f, 0.0f);
    *(Vec3WA *)&camera->frustumCorners[3] = t;
    SetCorner(t, -1.0f, -1.0f, 1.0f);
    *(Vec3WA *)&camera->frustumCorners[4] = t;
    SetCorner(t, 1.0f, -1.0f, 1.0f);
    *(Vec3WA *)&camera->frustumCorners[5] = t;
    SetCorner(t, -1.0f, 1.0f, 1.0f);
    *(Vec3WA *)&camera->frustumCorners[6] = t;
    SetCorner(t, 1.0f, 1.0f, 1.0f);
    *(Vec3WA *)&camera->frustumCorners[7] = t;
#ifdef CCC_PORT
    for (int i = 0; i < 8; i++) {
        camera->frustumCorners[i].x *= wideX;
        camera->frustumCorners[i].y *= wideY;
    }
#endif
    for (int i = 0; i < 8; i++)
        ProjectCorner(*(Vec3WA *)&camera->frustumCorners[i], &m, *(Vec3WA *)&camera->frustumCorners[i]);
    Plane_FromPoints((Plane *)&camera->frustumPlanes[0], (const Vec3Copy *)&camera->frustumCorners[1],
        (const Vec3Copy *)&camera->frustumCorners[0], (const Vec3Copy *)&camera->frustumCorners[2]);
    Plane_FromPoints((Plane *)&camera->frustumPlanes[1], (const Vec3Copy *)&camera->frustumCorners[7],
        (const Vec3Copy *)&camera->frustumCorners[6], (const Vec3Copy *)&camera->frustumCorners[5]);
    Plane_FromPoints((Plane *)&camera->frustumPlanes[2], (const Vec3Copy *)&camera->frustumCorners[6],
        (const Vec3Copy *)&camera->frustumCorners[2], (const Vec3Copy *)&camera->frustumCorners[4]);
    Plane_FromPoints((Plane *)&camera->frustumPlanes[3], (const Vec3Copy *)&camera->frustumCorners[3],
        (const Vec3Copy *)&camera->frustumCorners[7], (const Vec3Copy *)&camera->frustumCorners[5]);
    Plane_FromPoints((Plane *)&camera->frustumPlanes[4], (const Vec3Copy *)&camera->frustumCorners[3],
        (const Vec3Copy *)&camera->frustumCorners[2], (const Vec3Copy *)&camera->frustumCorners[6]);
    Plane_FromPoints((Plane *)&camera->frustumPlanes[5], (const Vec3Copy *)&camera->frustumCorners[0],
        (const Vec3Copy *)&camera->frustumCorners[1], (const Vec3Copy *)&camera->frustumCorners[4]);
    camera->dirty &= ~0x40;
}
