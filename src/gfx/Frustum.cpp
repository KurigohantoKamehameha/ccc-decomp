#include "game/frustum_funcs.h"
#include "game/geom_funcs.h"
#include "game/vec.h"

Vec3WA *Frustum_GetFace(Vec3WA *out, Vec3WA *corners, int face)
{
    switch (face) {
    case 0:
        out[0] = corners[0];
        out[1] = corners[2];
        out[2] = corners[3];
        out[3] = corners[1];
        break;
    case 1:
        out[0] = corners[4];
        out[1] = corners[5];
        out[2] = corners[7];
        out[3] = corners[6];
        break;
    case 2:
        out[0] = corners[0];
        out[1] = corners[4];
        out[2] = corners[6];
        out[3] = corners[2];
        break;
    case 3:
        out[0] = corners[1];
        out[1] = corners[3];
        out[2] = corners[7];
        out[3] = corners[5];
        break;
    case 4:
        out[0] = corners[2];
        out[1] = corners[6];
        out[2] = corners[7];
        out[3] = corners[3];
        break;
    case 5:
        out[0] = corners[0];
        out[1] = corners[1];
        out[2] = corners[5];
        out[3] = corners[4];
        break;
    }
    return out;
}

struct Plane {
    float a, b, c, d;
};

int Frustum_TestSphere(Vec3 *center, Plane *planes, void *corners, int positive, float radius)
{
    float dists[6];
    struct Vec4A normal;
    struct Vec4A verts[4];
    struct Vec4A hit;
    int i, count;
    count = 0;
    if (positive) {
        for (i = 0; i < 6; i++) {
            dists[i] = planes[i].a * center->x + planes[i].b * center->y + planes[i].c * center->z + planes[i].d;
            if (dists[i] >= 0.0f) {
                count++;
            }
        }
    } else {
        for (i = 0; i < 6; i++) {
            dists[i] = planes[i].a * center->x + planes[i].b * center->y + planes[i].c * center->z + planes[i].d;
            if (dists[i] <= 0.0f) {
                count++;
            }
        }
    }
    if (count == 6) {
        for (i = 0; i < 6; i++) {
            if (dists[i] < radius) {
                return 2;
            }
        }
        return 1;
    }
    for (i = 0; i < 6; i++) {
        normal.x = planes[i].a;
        normal.y = planes[i].b;
        normal.z = planes[i].c;
        Frustum_GetFace((Vec3WA *)verts, (Vec3WA *)corners, i);
        if (Geom_SphereVsFrustumFace(
                (Vec3Copy *)&hit, (const Vec3WA *)center, (const Vec3WA *)verts, (Vec3WA *)&normal, radius, 4)) {
            return 3;
        }
    }
    return 0;
}
