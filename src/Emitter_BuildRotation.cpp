#include "game/vec.h"
struct Emitter;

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
void Vfpu_Mat4Identity(Mat4A *);
void sceVfpuMatrix4RotX(Mat4A *, float, Mat4A *);
void sceVfpuMatrix4RotY(Mat4A *, float, Mat4A *);
void sceVfpuMatrix4RotZ(Mat4A *, float, Mat4A *);
void Mat4_RotateLocalXYZ(Mat4A *, Mat4A *, float, float, float);
void Mat4_RotateLocalXZY(Mat4A *, Mat4A *, float, float, float);
void Mat4_RotateLocalYXZ(Mat4A *, Mat4A *, float, float, float);
void Mat4_RotateLocalYZX(Mat4A *, Mat4A *, float, float, float);
void Mat4_RotateLocalZXY(Mat4A *, Mat4A *, float, float, float);
void Mat4_RotateLocalZYX(Mat4A *, Mat4A *, float, float, float);
}

extern "C" Mat4A *Emitter_BuildRotation(Emitter *emitter, void *r)
{
    Vfpu_Mat4Identity(&D_08AEFE80);
    if (!((-0.00001f < ((V3 *)r)->v[0] < 0.00001f) && (-0.00001f < ((V3 *)r)->v[1] < 0.00001f) && (-0.00001f < ((V3 *)r)->v[2] < 0.00001f))) {
        if (((V3 *)r)->x != 0.0f && ((V3 *)r)->y == 0.0f && ((V3 *)r)->z == 0.0f) {
            sceVfpuMatrix4RotX(&D_08AEFE80, ((V3 *)r)->x, &D_08AEFE80);
            return &D_08AEFE80;
        }
        if (((V3 *)r)->x == 0.0f && ((V3 *)r)->y != 0.0f && ((V3 *)r)->z == 0.0f) {
            sceVfpuMatrix4RotY(&D_08AEFE80, ((V3 *)r)->y, &D_08AEFE80);
            return &D_08AEFE80;
        }
        if (((V3 *)r)->x == 0.0f && ((V3 *)r)->y == 0.0f && ((V3 *)r)->z != 0.0f) {
            sceVfpuMatrix4RotZ(&D_08AEFE80, ((V3 *)r)->z, &D_08AEFE80);
            return &D_08AEFE80;
        }
        float z, y, x;
        x = ((O *)emitter)->rot.x;
        y = ((O *)emitter)->rot.y;
        z = ((O *)emitter)->rot.z;
        switch (((O *)emitter)->order) {
        case 0: {
            Mat4A t;
            Mat4_RotateLocalXYZ(&t, &D_08AEFE80, x, y, z);
            break;
        }
        case 1: {
            Mat4A t;
            Mat4_RotateLocalXZY(&t, &D_08AEFE80, x, y, z);
            break;
        }
        case 2: {
            Mat4A t;
            Mat4_RotateLocalYXZ(&t, &D_08AEFE80, x, y, z);
            break;
        }
        case 3: {
            Mat4A t;
            Mat4_RotateLocalYZX(&t, &D_08AEFE80, x, y, z);
            break;
        }
        case 4: {
            Mat4A t;
            Mat4_RotateLocalZXY(&t, &D_08AEFE80, x, y, z);
            break;
        }
        case 5: {
            Mat4A t;
            Mat4_RotateLocalZYX(&t, &D_08AEFE80, x, y, z);
            break;
        }
        }
    }
    return &D_08AEFE80;
}
