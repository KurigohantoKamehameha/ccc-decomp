#include "game/vec.h"
#include "game/angle_funcs.h"
#include "game/look_at_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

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
IMat Actor_GetHeadMatrix(void *);
double func_089952BC(double);
}

inline void UpdR(Bone *o, float &dst, float &out, float v)
{
    if (!(Angle_AbsDiff(v, dst) < 1.5f) || (o->flags & 4) || o->force) {
        dst = v;
        out = v;
    }
}

void LookAt_ReadHeadPose(ActorMotion *bone, int on)
{
    if (!on)
        return;
    Mat t;
    Mat *w = &((Bone *)bone)->world;
    Vfpu_Mat4Identity(w);
    if (((Bone *)bone)->actor && !(((Bone *)bone)->flags & 4))
        *(IMat *)w = Actor_GetHeadMatrix(((Bone *)bone)->actor);
    else
        Model_GetWorldMatrixById((Model *)(((Bone *)bone)->model), 4, w);
    if (w) {
        t.a = w->a;
        t.b = ((Bone *)bone)->world.b;
        t.c = ((Bone *)bone)->world.c;
        t.d = ((Bone *)bone)->world.d;
    }
    float a = Angle_Wrap360(Angle_ToDeg(Mat4_GetPitch((const Mat4 *)&t)));
    UpdR((Bone *)bone, ((Bone *)bone)->offsetX, ((Bone *)bone)->xOrigin, a);
    if (w) {
        t.a = w->a;
        t.b = ((Bone *)bone)->world.b;
        t.c = ((Bone *)bone)->world.c;
        t.d = ((Bone *)bone)->world.d;
    }
    a = Angle_Wrap360(Angle_ToDeg(Mat4_GetYaw(&t)));
    UpdR((Bone *)bone, ((Bone *)bone)->offsetY, ((Bone *)bone)->yOrigin, a);
    if (w) {
        t.a = w->a;
        t.b = ((Bone *)bone)->world.b;
        t.c = ((Bone *)bone)->world.c;
        t.d = ((Bone *)bone)->world.d;
    }
    float v = func_089952BC(Angle_ToDeg(Mat4_GetRoll(&t)));
    if (!(Angle_AbsDiff(v, ((Bone *)bone)->offsetZ) < 1.5f) || (((Bone *)bone)->flags & 4) || ((Bone *)bone)->force)
        ((Bone *)bone)->offsetZ = v;
}
