#include "game/vec.h"

struct Mat {
    Vec4A a, b, c, d;
};

struct IMat {
    int m[16];
};

struct Bone {
    char p00[4];
    void *model, *actor;
    float xOrigin;
    char p10[0x2C];
    float yOrigin;
    char p40[0x150];

    union {
        Mat world;
        IMat raw;
    };

    float offsetX, offsetY, offsetZ;
    char p1DC[0x5C];
    int flags;
    unsigned char force;
};

extern "C" {
void Vfpu_Mat4Identity(Mat *);
IMat Actor_GetHeadMatrix(void *);
void Model_GetWorldMatrixById(void *, int, Mat *);
float Mat4_GetPitch(Mat *);
float Mat4_GetYaw(Mat *);
float Mat4_GetRoll(Mat *);
float Angle_ToDeg(float);
float Angle_Wrap360(float);
float Angle_AbsDiff(float, float);
double func_089952BC(double);
}

inline void UpdR(Bone *o, float &dst, float &out, float v)
{
    if (!(Angle_AbsDiff(v, dst) < 1.5f) || (o->flags & 4) || o->force) {
        dst = v;
        out = v;
    }
}

extern "C" void LookAt_ReadHeadPose(Bone *bone, int on)
{
    if (!on)
        return;
    Mat t;
    Mat *w = &bone->world;
    Vfpu_Mat4Identity(w);
    if (bone->actor && !(bone->flags & 4))
        *(IMat *)w = Actor_GetHeadMatrix(bone->actor);
    else
        Model_GetWorldMatrixById(bone->model, 4, w);
    if (w) {
        t.a = w->a;
        t.b = bone->world.b;
        t.c = bone->world.c;
        t.d = bone->world.d;
    }
    float a = Angle_Wrap360(Angle_ToDeg(Mat4_GetPitch(&t)));
    UpdR(bone, bone->offsetX, bone->xOrigin, a);
    if (w) {
        t.a = w->a;
        t.b = bone->world.b;
        t.c = bone->world.c;
        t.d = bone->world.d;
    }
    a = Angle_Wrap360(Angle_ToDeg(Mat4_GetYaw(&t)));
    UpdR(bone, bone->offsetY, bone->yOrigin, a);
    if (w) {
        t.a = w->a;
        t.b = bone->world.b;
        t.c = bone->world.c;
        t.d = bone->world.d;
    }
    float v = func_089952BC(Angle_ToDeg(Mat4_GetRoll(&t)));
    if (!(Angle_AbsDiff(v, bone->offsetZ) < 1.5f) || (bone->flags & 4) || bone->force)
        bone->offsetZ = v;
}
