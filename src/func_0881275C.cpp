struct V4 { float x, y, z, w; } __attribute__((aligned(16)));
struct IMat { int m[16]; } __attribute__((aligned(16)));
struct Rows { V4 x, y, z, w; };
union Mat { IMat i; Rows r; };
struct Bone { char p00[4]; void *f4, *f8; char pC[0x30]; float f3C, f40; char p44[0x20]; int f64; char p68[4]; float f6C, f70; char p74[4]; float f78; char p7C[0x1B0]; int f22C; char p230[8]; int flags; char p23C[0x3C]; int f278; inline void Aim(float cur, float turn, int arg, int free); };
extern "C" { int func_08810220(float *); void func_0880FA84(float *, int, int, int); int func_088115F0(Bone *); int func_08811674(Bone *); void *func_088FD0A0(void *, int); void func_088FCBF0(void *, void *, Mat *); IMat func_08820760(void *); float func_08811548(Bone *, Mat *); double func_08988808(double); float func_0890FAD4(float, float);
float func_089195BC(Mat *); int func_08810220(float *); void func_0880FA84(float *, int, int, int); float func_089194FC(Mat *); float func_08919634(Mat *); void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotX(Mat *, Mat *, float); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void sceVfpuMatrix4RotZ(Mat *, Mat *, float); void func_08998C3C(Mat *, Mat *, float); void func_088FCC88(void *, void *, Mat *); void func_088FE1F0(void *, int, const void *, int);
extern const char D_089A8568[1], D_089A8580[1]; }
inline float Round(float v) { return func_08988808(v + 0.5f); }
inline float Fabs(float v) { return __builtin_allegrex_abs_s(v); }
inline void Bone::Aim(float cur, float turn, int arg, int free) { f6C = cur; f78 = turn + cur; func_0880FA84(&f6C, arg, func_08810220(&f3C), free); }
extern "C" void func_0881275C(Bone *o)
{
    if (!func_088115F0(o))
        return;
    if (!func_08811674(o))
        return;
    int part = 2;
    Mat m, t;
    void *node = func_088FD0A0(o->f4, part);
    if (0x40 & o->flags)
        func_088FCBF0(o->f4, node, &m);
    else if (o->f8 && !(o->flags & 4)) {
        t.i = func_08820760(o->f8);
        IMat *p = &t.i;
        m.i = *p;
    } else
        func_088FCBF0(o->f4, node, &m);
    float cur = func_08811548(o, &m);
    float Aturn;
    bool free;
    if (Fabs(func_0890FAD4(Round(o->f3C + o->f40), Round(cur))) - 30.0f <= 0.0f) {
        Aturn = 0.0f;
        free = !(o->flags & 4);
    } else {
        Mat w;
        func_088FCBF0(o->f4, node, &w);
        float ang = 57.29578f * func_089195BC(&w);
        Aturn = func_0890FAD4(Round(o->f3C + o->f40), Round(ang));
        float ab = Fabs(Aturn), lim = 30.0f, top = 60.0f;
        free = !(o->flags & 4);
        if (ab - lim <= 0.0f)
            Aturn = 0.0f;
        else {
            if (top < ab)
                lim += (ab - top);
            if (Aturn > 0.0f)
                Aturn -= lim;
            else
                Aturn += lim;
        }
    }
    o->f6C = cur;
    int fr = free;
    o->f78 = Aturn + cur;
    func_0880FA84(&o->f6C, o->f64, func_08810220(&o->f3C), fr);
    if (Aturn != 0.0f) {
        if (++o->f22C > 0)
            o->f22C = 1;
    } else
        o->f22C = 0;
    if (o->f22C > 0) {
        float ry = (o->f6C + o->f70) * 0.017453292f;
        V4 pos = m.r.w;
        float rx = func_089194FC(&m);
        float rz = func_08919634(&m);
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotZ(&m, &m, rz);
        sceVfpuMatrix4RotX(&m, &m, rx);
        sceVfpuMatrix4RotY(&m, &m, ry);
        func_08998C3C(&m, &m, 0.01f);
        m.r.w = pos;
        func_088FCC88(o->f4, node, &m);
        if (o->f278 == 9)
            func_088FE1F0(o->f4, part, D_089A8568, 6);
        else
            func_088FE1F0(o->f4, part, D_089A8580, 1);
    }
}
