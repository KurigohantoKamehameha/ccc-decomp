#include "game/vec.h"

extern "C" {
struct __attribute__((aligned(16))) Mtx4 {
    int m[16];
};

void Mat4_Inverse(struct Mtx4 *, void *);
void Vfpu_Mat4TransformVec4(struct Vec4A *, struct Mtx4 *, struct Vec4A *);

int Box_ContainsPoint(struct Vec3 *a0, struct Vec3 *a1, struct Vec3 *a2, void *a3)
{
    struct Mtx4 m2;
    struct Vec3 p;
    struct Mtx4 m1;
    struct Vec4A r;
    struct Vec4A v;
    Mat4_Inverse(&m1, a3);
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
}
