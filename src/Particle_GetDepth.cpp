#include "game/vec.h"
#include "game/effect_camera_funcs.h"
#include "game/mat4_funcs.h"
#include "game/particle_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
typedef struct Obj {
    char pad0[0x30];
    float x;
    float y;
    float z;
} Obj;

int Particle_GetDepth(int a, Emitter *emitter, int *oArg, float *depth)
{
    int b = (int)emitter;
    Obj *o = (Obj *)oArg;
    Vec4 v;
    Mat4 m;
    EffectCamera_GetView(&m);
    Vfpu_Vec3Set(&v, o->x, o->y, o->z);
    Mat4_TransformPoint((float *)&v, (const float *)&v, (const float *)&m);
    if (depth != 0)
        *depth = v.z;
    return 1;
}
}
