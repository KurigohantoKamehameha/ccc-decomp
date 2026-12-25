#include "game/camera.h"
#include "game/camera_funcs.h"
#include "game/plane_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
Mat4A Mat4_Inverse(Mat4A *);
}

inline void Set(Vec3WA &out, float x, float y, float z)
{
    out.x = x;
    out.y = y;
    out.z = z;
}

inline void Xf(Vec3WA &out, Mat4A *matrix, const Vec3WA &input)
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

extern "C" void Camera_UpdateFrustum(Camera *camera)
{
    if (!(camera->dirty & 0x40))
        return;
    Mat4A m;
    Vec3WA t;
    Vec3WA *pt = &t;
    Mat4A pr = *(Mat4A *)Camera_GetProjection(camera);
    Mat4A vw = *(Mat4A *)Camera_GetView(camera);
    Vfpu_Mat4Mul(&m, &pr, &vw);
    m = Mat4_Inverse(&m);
    Set(t, -1.0f, -1.0f, 0.0f);
    *(Vec3WA *)&camera->frustumCorners[0] = t;
    Set(t, 1.0f, -1.0f, 0.0f);
    *(Vec3WA *)&camera->frustumCorners[1] = t;
    Set(t, -1.0f, 1.0f, 0.0f);
    *(Vec3WA *)&camera->frustumCorners[2] = t;
    Set(t, 1.0f, 1.0f, 0.0f);
    *(Vec3WA *)&camera->frustumCorners[3] = t;
    Set(t, -1.0f, -1.0f, 1.0f);
    *(Vec3WA *)&camera->frustumCorners[4] = t;
    Set(t, 1.0f, -1.0f, 1.0f);
    *(Vec3WA *)&camera->frustumCorners[5] = t;
    Set(t, -1.0f, 1.0f, 1.0f);
    *(Vec3WA *)&camera->frustumCorners[6] = t;
    Set(t, 1.0f, 1.0f, 1.0f);
    *(Vec3WA *)&camera->frustumCorners[7] = t;
    for (int i = 0; i < 8; i++)
        Xf(*(Vec3WA *)&camera->frustumCorners[i], &m, *(Vec3WA *)&camera->frustumCorners[i]);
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