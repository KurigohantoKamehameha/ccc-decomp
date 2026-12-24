#include "game/vec.h"
struct Camera;

struct Cam {
    int dirty;
    char p[0x15C];
    Vec3WA v[8];
    Vec3WA pl[6];
};

extern "C" {
Mat4A *Camera_GetProjection(Cam *);
Mat4A *Camera_GetView(Cam *);
void Vfpu_Mat4Mul(Mat4A *, Mat4A *, Mat4A *);
Mat4A Mat4_Inverse(Mat4A *);
void Vfpu_Mat4TransformVec4(Vec4A *, Mat4A *, Vec4A *);
void Plane_FromPoints(Vec3WA *, Vec3WA *, Vec3WA *, Vec3WA *);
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
    Mat4A pr = *Camera_GetProjection((Cam *)camera);
    Mat4A vw = *Camera_GetView((Cam *)camera);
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
    Plane_FromPoints(&((Cam *)camera)->pl[0], &((Cam *)camera)->v[1], &((Cam *)camera)->v[0], &((Cam *)camera)->v[2]);
    Plane_FromPoints(&((Cam *)camera)->pl[1], &((Cam *)camera)->v[7], &((Cam *)camera)->v[6], &((Cam *)camera)->v[5]);
    Plane_FromPoints(&((Cam *)camera)->pl[2], &((Cam *)camera)->v[6], &((Cam *)camera)->v[2], &((Cam *)camera)->v[4]);
    Plane_FromPoints(&((Cam *)camera)->pl[3], &((Cam *)camera)->v[3], &((Cam *)camera)->v[7], &((Cam *)camera)->v[5]);
    Plane_FromPoints(&((Cam *)camera)->pl[4], &((Cam *)camera)->v[3], &((Cam *)camera)->v[2], &((Cam *)camera)->v[6]);
    Plane_FromPoints(&((Cam *)camera)->pl[5], &((Cam *)camera)->v[0], &((Cam *)camera)->v[1], &((Cam *)camera)->v[4]);
    ((Cam *)camera)->dirty &= ~0x40;
}