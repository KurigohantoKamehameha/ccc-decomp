#include "game/vec.h"
#include "game/model_clip_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
float sqrtf(float);

void ModelClip_TransformPlane(Vec4 *out, Vec4 *plane, Vec4 *m)
{
    float depth;
    depth = plane->z;
    float len = plane->w;
    float ax = plane->x, y = plane->y, z = depth;
    float oz;
    float zw = len;
    float px = -(ax * zw), py = -(y * zw), pz = -(z * zw);
    len = sqrtf(ax * ax + y * y + z * z);
    float nx = ax / len, ny = y / len, nz = z / len;
    ax = px * m[0].x + py * m[1].x + pz * m[2].x + m[3].x;
    zw = px * m[0].y + py * m[1].y + pz * m[2].y + m[3].y;
    float tz = px * m[0].z + py * m[1].z + pz * m[2].z + m[3].z;
    float yy = m[1].y;
    px = nx * m[0].x + ny * m[1].x + nz * m[2].x;
    len = nx * m[0].y + yy * ny + nz * m[2].y;
    oz = nx * m[0].z + ny * m[1].z + nz * m[2].z;
    nx = sqrtf(px * px + len * len + oz * oz);
    out->x = px / nx;
    out->z = oz / nx;
    out->y = len / nx;
    out->w = -(out->x * ax + out->y * zw + out->z * tz);
}
#ifdef __cplusplus
}
#endif
