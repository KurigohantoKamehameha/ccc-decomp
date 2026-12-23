#include "game/vec.h"

struct IMat { int m[16]; };
struct FMat { Vec4 x, y, z, w; FMat() {} FMat(const Vec4 &a, const Vec4 &b, const Vec4 &c, const Vec4 &d) : x(a), y(b), z(c), w(d) {} };
struct S;
extern "C" IMat Actor_GetWorldMatrix(S *);
struct S { char p[0x430]; IMat f430; };
extern "C" void Actor_UpdateWorldMatrix(S *s)
{
    FMat a;
    *(IMat *)&a = Actor_GetWorldMatrix(s);
    FMat b(a.x, a.y, a.z, a.w);
    s->f430 = *(IMat *)&b;
}
