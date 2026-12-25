#include "game/vec.h"
#include "game/emitter_funcs.h"
#include "game/mat4_funcs.h"
#include "game/vfpu_funcs.h"

struct V3 {
    union {
        struct {
            float x, y, z;
        };

        float v[3];
    };
};

struct O {
    char p[0x6C];
    V3 rot;
    char q[0xAC - 0x78];
    int order;
};

extern "C" {
extern Mat4A D_08AEFE80;
}

Mat4A *Emitter_BuildRotation(Emitter *emitter, void *rotation)
{
    Vfpu_Mat4Identity(&D_08AEFE80);
    if (!((-0.00001f < ((V3 *)rotation)->v[0] < 0.00001f) && (-0.00001f < ((V3 *)rotation)->v[1] < 0.00001f) &&
            (-0.00001f < ((V3 *)rotation)->v[2] < 0.00001f))) {
        if (((V3 *)rotation)->x != 0.0f && ((V3 *)rotation)->y == 0.0f && ((V3 *)rotation)->z == 0.0f) {
            sceVfpuMatrix4RotX(&D_08AEFE80, &D_08AEFE80, ((V3 *)rotation)->x);
            return &D_08AEFE80;
        }
        if (((V3 *)rotation)->x == 0.0f && ((V3 *)rotation)->y != 0.0f && ((V3 *)rotation)->z == 0.0f) {
            sceVfpuMatrix4RotY(&D_08AEFE80, &D_08AEFE80, ((V3 *)rotation)->y);
            return &D_08AEFE80;
        }
        if (((V3 *)rotation)->x == 0.0f && ((V3 *)rotation)->y == 0.0f && ((V3 *)rotation)->z != 0.0f) {
            sceVfpuMatrix4RotZ(&D_08AEFE80, &D_08AEFE80, ((V3 *)rotation)->z);
            return &D_08AEFE80;
        }
        float z, y, x;
        x = ((O *)emitter)->rot.x;
        y = ((O *)emitter)->rot.y;
        z = ((O *)emitter)->rot.z;
        switch (((O *)emitter)->order) {
        case 0: {
            Mat4A temp;
            Mat4_RotateLocalXYZ((Mat4 *)&temp, (Mat4 *)&D_08AEFE80, x, y, z);
            break;
        }
        case 1: {
            Mat4A temp;
            Mat4_RotateLocalXZY((Mat4 *)&temp, (Mat4 *)&D_08AEFE80, x, y, z);
            break;
        }
        case 2: {
            Mat4A temp;
            Mat4_RotateLocalYXZ((Mat4 *)&temp, (Mat4 *)&D_08AEFE80, x, y, z);
            break;
        }
        case 3: {
            Mat4A temp;
            Mat4_RotateLocalYZX((Mat4 *)&temp, (Mat4 *)&D_08AEFE80, x, y, z);
            break;
        }
        case 4: {
            Mat4A temp;
            Mat4_RotateLocalZXY((Mat4 *)&temp, (Mat4 *)&D_08AEFE80, x, y, z);
            break;
        }
        case 5: {
            Mat4A temp;
            Mat4_RotateLocalZYX((Mat4 *)&temp, (Mat4 *)&D_08AEFE80, x, y, z);
            break;
        }
        }
    }
    return &D_08AEFE80;
}
