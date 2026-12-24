#include "game/vec.h"
struct Emitter;

extern "C" {
typedef struct Obj {
    char pad0[0x30];
    float x;
    float y;
    float z;
} Obj;

void EffectCamera_GetView(Mat4 *m);
void Vfpu_Vec3Set(Vec4 *v, float x, float y, float z);
void Mat4_TransformPoint(Vec4 *out, Vec4 *in, Mat4 *m);

int Particle_GetDepth(int a, Emitter *emitter, int *oArg, float *depth)
{
    int b = (int)emitter;
    Obj *o = (Obj *)oArg;
    Vec4 v;
    Mat4 m;
    EffectCamera_GetView(&m);
    Vfpu_Vec3Set(&v, o->x, o->y, o->z);
    Mat4_TransformPoint(&v, &v, &m);
    if (depth != 0)
        *depth = v.z;
    return 1;
}
}
