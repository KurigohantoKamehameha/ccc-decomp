#include "game/vec.h"
#include "game/camera_funcs.h"
#include "game/plane_funcs.h"
#include "game/vfpu_funcs.h"
struct Camera;

struct Cam {
    int dirty;
    char p[0x15C];
    Vec3WA v[8];
    Vec3WA pl[6];
};

extern "C" {
Mat4A Mat4_Inverse(Mat4A *);
}

inline void Set(Vec3WA &t, float x, float y, float z)
{
    t.x = x;
    t.y = y;
    t.z = z;
}

inline void Xf(Vec3WA &o, Mat4A *m, const Vec3WA &a)
{
    Vec4A r, i;
    i.x = a.x;
    i.y = a.y;
    i.z = a.z;
    i.w = 1.0f;
    Vfpu_Mat4TransformVec4(&r, m, &i);
    if (r.w != 0.0f) {
        o.x = r.x / r.w;
        o.y = r.y / r.w;
        o.z = r.z / r.w;
    } else {
        o.x = r.x;
        o.y = r.y;
        o.z = r.z;
    }
}

extern "C" void Camera_UpdateFrustum(Camera *camera)
{
    if (!(((Cam *)camera)->dirty & 0x40))
        return;
    Mat4A m;
    Vec3WA t;
    Vec3WA *pt = &t;
    Mat4A pr = *(Mat4A *)Camera_GetProjection((Camera *)((Cam *)camera));
    Mat4A vw = *(Mat4A *)Camera_GetView((Camera *)((Cam *)camera));
    Vfpu_Mat4Mul(&m, &pr, &vw);
    m = Mat4_Inverse(&m);
    Set(t, -1.0f, -1.0f, 0.0f);
    ((Cam *)camera)->v[0] = t;
    Set(t, 1.0f, -1.0f, 0.0f);
    ((Cam *)camera)->v[1] = t;
    Set(t, -1.0f, 1.0f, 0.0f);
    ((Cam *)camera)->v[2] = t;
    Set(t, 1.0f, 1.0f, 0.0f);
    ((Cam *)camera)->v[3] = t;
    Set(t, -1.0f, -1.0f, 1.0f);
    ((Cam *)camera)->v[4] = t;
    Set(t, 1.0f, -1.0f, 1.0f);
    ((Cam *)camera)->v[5] = t;
    Set(t, -1.0f, 1.0f, 1.0f);
    ((Cam *)camera)->v[6] = t;
    Set(t, 1.0f, 1.0f, 1.0f);
    ((Cam *)camera)->v[7] = t;
    for (int i = 0; i < 8; i++)
        Xf(((Cam *)camera)->v[i], &m, ((Cam *)camera)->v[i]);
    Plane_FromPoints((Plane *)(&((Cam *)camera)->pl[0]), (const Vec3Copy *)(&((Cam *)camera)->v[1]),
        (const Vec3Copy *)(&((Cam *)camera)->v[0]), (const Vec3Copy *)(&((Cam *)camera)->v[2]));
    Plane_FromPoints((Plane *)(&((Cam *)camera)->pl[1]), (const Vec3Copy *)(&((Cam *)camera)->v[7]),
        (const Vec3Copy *)(&((Cam *)camera)->v[6]), (const Vec3Copy *)(&((Cam *)camera)->v[5]));
    Plane_FromPoints((Plane *)(&((Cam *)camera)->pl[2]), (const Vec3Copy *)(&((Cam *)camera)->v[6]),
        (const Vec3Copy *)(&((Cam *)camera)->v[2]), (const Vec3Copy *)(&((Cam *)camera)->v[4]));
    Plane_FromPoints((Plane *)(&((Cam *)camera)->pl[3]), (const Vec3Copy *)(&((Cam *)camera)->v[3]),
        (const Vec3Copy *)(&((Cam *)camera)->v[7]), (const Vec3Copy *)(&((Cam *)camera)->v[5]));
    Plane_FromPoints((Plane *)(&((Cam *)camera)->pl[4]), (const Vec3Copy *)(&((Cam *)camera)->v[3]),
        (const Vec3Copy *)(&((Cam *)camera)->v[2]), (const Vec3Copy *)(&((Cam *)camera)->v[6]));
    Plane_FromPoints((Plane *)(&((Cam *)camera)->pl[5]), (const Vec3Copy *)(&((Cam *)camera)->v[0]),
        (const Vec3Copy *)(&((Cam *)camera)->v[1]), (const Vec3Copy *)(&((Cam *)camera)->v[4]));
    ((Cam *)camera)->dirty &= ~0x40;
}