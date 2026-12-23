#include "game/vec.h"

struct Mat { Vec4A a, b, c, d; };
struct IMat { int m[16]; };
struct Bone { char p00[4]; void *f4, *f8; float fC; char p10[0x2C]; float f3C; char p40[0x150]; union { Mat world; IMat raw; }; float f1D0, f1D4, f1D8; char p1DC[0x5C]; int flags; unsigned char force; };
extern "C" {
void Vfpu_Mat4Identity(Mat *); IMat Actor_GetHeadMatrix(void *); void Model_GetWorldMatrixById(void *, int, Mat *);
float Mat4_GetPitch(Mat *); float Mat4_GetYaw(Mat *); float Mat4_GetRoll(Mat *); float Angle_ToDeg(float); float Angle_Wrap360(float); float Angle_AbsDiff(float, float); double func_089952BC(double);
}
inline void UpdR(Bone *o, float &dst, float &out, float v) { if (!(Angle_AbsDiff(v, dst) < 1.5f) || (o->flags & 4) || o->force) { dst = v; out = v; } }
extern "C" void LookAt_ReadHeadPose(Bone *o, int on)
{
    if (!on)
        return;
    Mat t;
    Mat *w = &o->world;
    Vfpu_Mat4Identity(w);
    if (o->f8 && !(o->flags & 4))
        *(IMat *)w = Actor_GetHeadMatrix(o->f8);
    else
        Model_GetWorldMatrixById(o->f4, 4, w);
    if (w) {
        t.a = w->a;
        t.b = o->world.b;
        t.c = o->world.c;
        t.d = o->world.d;
    }
    float a = Angle_Wrap360(Angle_ToDeg(Mat4_GetPitch(&t)));
    UpdR(o, o->f1D0, o->fC, a);
    if (w) {
        t.a = w->a;
        t.b = o->world.b;
        t.c = o->world.c;
        t.d = o->world.d;
    }
    a = Angle_Wrap360(Angle_ToDeg(Mat4_GetYaw(&t)));
    UpdR(o, o->f1D4, o->f3C, a);
    if (w) {
        t.a = w->a;
        t.b = o->world.b;
        t.c = o->world.c;
        t.d = o->world.d;
    }
    float v = func_089952BC(Angle_ToDeg(Mat4_GetRoll(&t)));
    if (!(Angle_AbsDiff(v, o->f1D8) < 1.5f) || (o->flags & 4) || o->force)
        o->f1D8 = v;
}
