#include "game/frustum_funcs.h"
#include "game/geom_funcs.h"
#include "game/vec.h"

inline void Set(Vec3WA *d, const Vec3WA &a, const Vec3WA &b, const Vec3WA &c, const Vec3WA &e)
{
    d[0] = a;
    d[1] = b;
    d[2] = c;
    d[3] = e;
}

Vec3WA *Frustum_GetFace(Vec3WA *d, Vec3WA *s, int k)
{
    switch (k) {
    case 0:
        d[0] = s[0];
        d[1] = s[2];
        d[2] = s[3];
        d[3] = s[1];
        break;
    case 1:
        d[0] = s[4];
        d[1] = s[5];
        d[2] = s[7];
        d[3] = s[6];
        break;
    case 2:
        d[0] = s[0];
        d[1] = s[4];
        d[2] = s[6];
        d[3] = s[2];
        break;
    case 3:
        d[0] = s[1];
        d[1] = s[3];
        d[2] = s[7];
        d[3] = s[5];
        break;
    case 4:
        d[0] = s[2];
        d[1] = s[6];
        d[2] = s[7];
        d[3] = s[3];
        break;
    case 5:
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[5];
        d[3] = s[4];
        break;
    }
    return d;
}

struct Plane {
    float a, b, c, d;
};

int Frustum_TestSphere(Vec3 *a0, Plane *a1, void *a2, int a3, float f0)
{
    float dists[6];
    struct Vec4A normal;
    struct Vec4A verts[4];
    struct Vec4A hit;
    int i, cnt;
    cnt = 0;
    if (a3) {
        for (i = 0; i < 6; i++) {
            dists[i] = a1[i].a * a0->x + a1[i].b * a0->y + a1[i].c * a0->z + a1[i].d;
            if (dists[i] >= 0.0f) {
                cnt++;
            }
        }
    } else {
        for (i = 0; i < 6; i++) {
            dists[i] = a1[i].a * a0->x + a1[i].b * a0->y + a1[i].c * a0->z + a1[i].d;
            if (dists[i] <= 0.0f) {
                cnt++;
            }
        }
    }
    if (cnt == 6) {
        for (i = 0; i < 6; i++) {
            if (dists[i] < f0) {
                return 2;
            }
        }
        return 1;
    }
    for (i = 0; i < 6; i++) {
        normal.x = a1[i].a;
        normal.y = a1[i].b;
        normal.z = a1[i].c;
        Frustum_GetFace((Vec3WA *)verts, (Vec3WA *)a2, i);
        if (Geom_SphereVsFrustumFace(
                (Vec3Copy *)&hit, (const Vec3WA *)a0, (const Vec3WA *)verts, (Vec3WA *)&normal, f0, 4)) {
            return 3;
        }
    }
    return 0;
}
