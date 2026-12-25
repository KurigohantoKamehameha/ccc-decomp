#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/mat4_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern Mat4A g_EmitterRotation;
}

Mat4A *Emitter_BuildRotation(Emitter *emitter, void *rotation)
{
    Vec3 *rot = (Vec3 *)rotation;
    Vfpu_Mat4Identity(&g_EmitterRotation);
    if (!((-0.00001f < ((float *)rotation)[0] < 0.00001f) && (-0.00001f < ((float *)rotation)[1] < 0.00001f) &&
            (-0.00001f < ((float *)rotation)[2] < 0.00001f))) {
        if (((Vec3 *)rotation)->x != 0.0f && ((Vec3 *)rotation)->y == 0.0f && ((Vec3 *)rotation)->z == 0.0f) {
            sceVfpuMatrix4RotX(&g_EmitterRotation, &g_EmitterRotation, ((Vec3 *)rotation)->x);
            return &g_EmitterRotation;
        }
        if (((Vec3 *)rotation)->x == 0.0f && ((Vec3 *)rotation)->y != 0.0f && ((Vec3 *)rotation)->z == 0.0f) {
            sceVfpuMatrix4RotY(&g_EmitterRotation, &g_EmitterRotation, ((Vec3 *)rotation)->y);
            return &g_EmitterRotation;
        }
        if (((Vec3 *)rotation)->x == 0.0f && ((Vec3 *)rotation)->y == 0.0f && ((Vec3 *)rotation)->z != 0.0f) {
            sceVfpuMatrix4RotZ(&g_EmitterRotation, &g_EmitterRotation, ((Vec3 *)rotation)->z);
            return &g_EmitterRotation;
        }
        float z, y, x;
        x = emitter->shape.rotation.x;
        y = emitter->shape.rotation.y;
        z = emitter->shape.rotation.z;
        switch (emitter->rotationOrder) {
        case 0: {
            Mat4A temp;
            Mat4_RotateLocalXYZ((Mat4 *)&temp, (Mat4 *)&g_EmitterRotation, x, y, z);
            break;
        }
        case 1: {
            Mat4A temp;
            Mat4_RotateLocalXZY((Mat4 *)&temp, (Mat4 *)&g_EmitterRotation, x, y, z);
            break;
        }
        case 2: {
            Mat4A temp;
            Mat4_RotateLocalYXZ((Mat4 *)&temp, (Mat4 *)&g_EmitterRotation, x, y, z);
            break;
        }
        case 3: {
            Mat4A temp;
            Mat4_RotateLocalYZX((Mat4 *)&temp, (Mat4 *)&g_EmitterRotation, x, y, z);
            break;
        }
        case 4: {
            Mat4A temp;
            Mat4_RotateLocalZXY((Mat4 *)&temp, (Mat4 *)&g_EmitterRotation, x, y, z);
            break;
        }
        case 5: {
            Mat4A temp;
            Mat4_RotateLocalZYX((Mat4 *)&temp, (Mat4 *)&g_EmitterRotation, x, y, z);
            break;
        }
        }
    }
    return &g_EmitterRotation;
}
