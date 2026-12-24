#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

struct __attribute__((aligned(16))) M3 {
    float m[12];
};

extern "C" Mat4 *EffectCamera_GetView(Mat4 *);
extern "C" Mat4 *EffectCamera_GetProjection(Mat4 *);
extern "C" void Mat4_TransformPoint(Vec3 *, Vec3 *, Mat4 *);

extern "C" Vec3 *EffectCamera_ProjectPoint(Vec3 *out, Vec3 *in)
{
    Mat4 proj;
    Mat4 cam;
    M3 view;
    Vfpu_Mat4Identity((Mat4 *)&view);
    Vec4A p;
    p.x = in->x;
    p.y = in->y;
    p.z = in->z;
    Vfpu_Mat4Mul((Mat4 *)&view, EffectCamera_GetView(&proj), (Mat4 *)&view);
    Vec3 q;
    q.x = p.x;
    q.y = p.y;
    q.z = p.z;
    if (q.z == 0.0f)
        return 0;
    float w = 1.0f / -q.z;
    Mat4_TransformPoint(&q, &q, EffectCamera_GetProjection(&cam));
    Vfpu_Vec3Scale(&q, &q, w);
    out->x = (q.x * 0.5f + 0.5f) * 480.0f;
    out->y = (q.y * -0.5f + 0.5f) * 272.0f;
    out->z = (q.z + 1.0f) * 16777215.0f;
    return out;
}
