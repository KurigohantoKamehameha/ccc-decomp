#include "game/vec.h"

extern "C" {
void Mat4_Inverse(Mat4 *, void *);
void Vfpu_Mat4TransformVec4(Vec4 *, Mat4 *, Vec4 *);
void *memcpy(void *, const void *, unsigned int);
double sqrt(double);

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
}
