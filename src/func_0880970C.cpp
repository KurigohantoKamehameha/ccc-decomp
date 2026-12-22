struct V4 { float x, y, z, w; };
struct IMat { int m[16]; };
struct FMat { V4 x, y, z, w; FMat() {} FMat(const V4 &a, const V4 &b, const V4 &c, const V4 &d) : x(a), y(b), z(c), w(d) {} };
struct S;
extern "C" IMat func_08809900(S *);
struct S { char p[0x430]; IMat f430; };
extern "C" void func_0880970C(S *s)
{
    FMat a;
    *(IMat *)&a = func_08809900(s);
    FMat b(a.x, a.y, a.z, a.w);
    s->f430 = *(IMat *)&b;
}
