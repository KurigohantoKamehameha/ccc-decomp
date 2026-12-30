#include "game/box_funcs.h"
#include "game/libc_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Mat4_Inverse(Mat4 *, void *);
}

struct __attribute__((aligned(16))) Mtx4 {
    int m[16];
};

int Box_ContainsPoint(Vec3 *a0, Vec3 *a1, Vec3 *a2, const Mat44A *matrix)
{
    struct Mtx4 m2;
    struct Vec3 p;
    struct Mtx4 m1;
    struct Vec4A r;
    struct Vec4A v;
    Mat4_Inverse((Mat4 *)&m1, (void *)matrix);
    m2 = m1;
    v.x = a0->x;
    v.y = a0->y;
    v.z = a0->z;
    v.w = 1.0f;
    Vfpu_Mat4TransformVec4(&r, &m2, &v);
    if (r.w != 0.0f) {
        p.x = r.x / r.w;
        p.y = r.y / r.w;
        p.z = r.z / r.w;
    } else {
        p.x = r.x;
        p.y = r.y;
        p.z = r.z;
    }
    if (p.x >= a1->x && p.y >= a1->y && p.z >= a1->z && p.x <= a2->x && p.y <= a2->y && p.z <= a2->z) {
        return 1;
    }
    return 0;
}

float Box_GetDistance(Vec4 *pos, Vec4 *mn, Vec4 *mx, Mat4A *obj)
{
    float d = 0.0f;
    Mat4 m;
    Vec4 p;
    Vec4 *pp = &p;
    if (obj) {
        Mat4 t;
        Vec4 o;
        Vec4 v;
        Mat4_Inverse(&t, obj);
        m = t;
        v.x = pos->x;
        v.y = pos->y;
        v.z = pos->z;
        v.w = 1.0f;
        Vfpu_Mat4TransformVec4(&o, &m, &v);
        if (o.w != 0.0f) {
            p.x = o.x / o.w;
            p.y = o.y / o.w;
            p.z = o.z / o.w;
        } else {
            p.x = o.x;
            p.y = o.y;
            p.z = o.z;
        }
    } else {
        memcpy(pp, pos, sizeof(Vec4));
    }
    if (p.x < mn->x)
        d += (p.x - mn->x) * (p.x - mn->x);
    if (p.x > mx->x)
        d += (p.x - mx->x) * (p.x - mx->x);
    if (p.y < mn->y)
        d += (p.y - mn->y) * (p.y - mn->y);
    if (p.y > mx->y)
        d += (p.y - mx->y) * (p.y - mx->y);
    if (p.z < mn->z)
        d += (p.z - mn->z) * (p.z - mn->z);
    if (p.z > mx->z)
        d += (p.z - mx->z) * (p.z - mx->z);
    return sqrt(d);
}
