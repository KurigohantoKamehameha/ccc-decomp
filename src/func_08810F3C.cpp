struct V4 { float x, y, z, w; } __attribute__((aligned(16)));
struct Mat { V4 a, b, c, d; };
struct IMat { int m[16]; };
struct Bone { char p00[4]; void *f4, *f8; float fC; char p10[0x2C]; float f3C; char p40[0x150]; union { Mat world; IMat raw; }; float f1D0, f1D4, f1D8; char p1DC[0x5C]; int flags; unsigned char force; };
extern "C" {
void Vfpu_Mat4Identity(Mat *); IMat func_08820388(void *); void func_088FCF98(void *, int, Mat *);
float func_089194FC(Mat *); float func_089195BC(Mat *); float func_08919634(Mat *); float func_0890FAC0(float); float func_0890FBC4(float); float func_0890FB48(float, float); double func_089952BC(double);
}
inline void UpdR(Bone *o, float &dst, float &out, float v) { if (!(func_0890FB48(v, dst) < 1.5f) || (o->flags & 4) || o->force) { dst = v; out = v; } }
extern "C" void func_08810F3C(Bone *o, int on)
{
    if (!on)
        return;
    Mat t;
    Mat *w = &o->world;
    Vfpu_Mat4Identity(w);
    if (o->f8 && !(o->flags & 4))
        *(IMat *)w = func_08820388(o->f8);
    else
        func_088FCF98(o->f4, 4, w);
    if (w) {
        t.a = w->a;
        t.b = o->world.b;
        t.c = o->world.c;
        t.d = o->world.d;
    }
    float a = func_0890FBC4(func_0890FAC0(func_089194FC(&t)));
    UpdR(o, o->f1D0, o->fC, a);
    if (w) {
        t.a = w->a;
        t.b = o->world.b;
        t.c = o->world.c;
        t.d = o->world.d;
    }
    a = func_0890FBC4(func_0890FAC0(func_089195BC(&t)));
    UpdR(o, o->f1D4, o->f3C, a);
    if (w) {
        t.a = w->a;
        t.b = o->world.b;
        t.c = o->world.c;
        t.d = o->world.d;
    }
    float v = func_089952BC(func_0890FAC0(func_08919634(&t)));
    if (!(func_0890FB48(v, o->f1D8) < 1.5f) || (o->flags & 4) || o->force)
        o->f1D8 = v;
}
