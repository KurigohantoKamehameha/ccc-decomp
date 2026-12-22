struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct P3 { float x, y, z; };
struct __attribute__((aligned(16))) IMat { int m[16]; };
struct Mat { V4 x, y, z, w; };
struct Turn { float f0, f4; int f8; float fC; int limit, frame; float f18, f1C, f20; char p24[8]; };
struct O { int f0, f4, f8; Turn yaw; char p38[4]; Turn pitch; char p68[0x38]; V pos, rot; char pC0[0x110]; float f1D0, f1D4; char p1D8[8]; V f1E0; char p1F0[0x20]; float f210, f214; char p218[8]; int mode; char p224[0xC]; float f230; char p234[4]; int flags; unsigned char f23C, f23D; char p23E[3]; unsigned char f241; char p242[0x36]; int kind; };
extern "C" {
IMat func_08820760(int); void func_088FCF98(int, int, IMat *); float func_089194FC(IMat *); float func_089195BC(IMat *);
void func_088123FC(O *, const V *, const V *); void func_08810CDC(O *, float); void Vfpu_Mat4Identity(Mat *);
void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998BD4(V4 *, Mat *, V4 *);
void func_0881178C(int, const V *, const V *, const V *, float *);
float func_0890FB48(float, float); float func_0890FBC4(float); int func_08810220(Turn *); bool func_0890FBA4(float, float, float);
float func_0890FAD4(float, float); double fabs(double); extern const double D_089A8560; void func_0880FDB0(Turn *, int, bool, bool); void func_08810150(Turn *, int, bool);
P3 func_0890FD6C(const P3 *, float); void func_08810080(Turn *, int, bool); void func_0880FA84(Turn *, int, bool, bool);
}
inline float Sq(const V &v) { return v.x * v.x + v.y * v.y + v.z * v.z; }
inline void Fwd(V &v) { v.x = 0.0f; v.y = 0.0f; v.z = 1.0f; }
inline void RotFwd(V &dir, const V *rot) {
    V4 v; Mat m; v.x = 0.0f; v.y = 0.0f; v.z = 1.0f; v.w = 1.0f; V4 *q = &v;
    Vfpu_Mat4Identity(&m); sceVfpuMatrix4RotY(&m, &m, rot->y); func_08998BD4(q, &m, q);
    dir.x = v.x; dir.z = v.z;
}
extern "C" void func_08811D54(O *o, const V *pos, const V *rot, float spd)
{
    if (o->kind < 0)
        return;
    V ang;
    ang.x = 0.0f;
    ang.y = 0.0f;
    ang.z = 0.0f;
    V dir;
    float yaw, pitch;
    IMat m;
    IMat t;
    if (o->f4) {
        if (o->f8 && !(o->flags & 4)) {
            t = func_08820760(o->f8);
            const IMat &q = t;
            m = q;
        } else
            func_088FCF98(o->f4, 2, &m);
        ang.x = func_089194FC(&m);
        ang.y = func_089195BC(&m);
    }
    func_088123FC(o, pos, &ang);
    func_08810CDC(o, spd);
    V *pd = &dir;
    Fwd(dir);
    {
        V4 v;
        Mat m;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1.0f;
        v.w = 1.0f;
        V4 *q = &v;
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotY(&m, &m, rot->y);
        func_08998BD4(q, &m, q);
        dir.x = v.x;
        dir.z = v.z;
    }
    yaw = 0.0f;
    if (o->mode == 3)
        yaw = o->f1D0 + o->f210;
    else
        func_0881178C(0, &o->f1E0, pos, rot, &yaw);
    bool en = false, en2;
    if (o->mode != 3) {
        if (func_0890FB48(o->f1D0, yaw) < 60.0f)
            en = true;
        else if (o->flags & 4)
            en = true;
    } else
        en = true;
    en2 = true;
    pitch = 0.0f;
    if (o->mode == 3)
        pitch = o->f1D4 + o->f214;
    else {
        func_0881178C(1, &o->f1E0, pos, rot, &pitch);
        pitch = func_0890FBC4(pitch);
    }
    if (o->mode != 3) {
        V d;
        float dx = o->f1E0.x - pos->x, dz = o->f1E0.z - pos->z;
        d.x = dx;
        d.y = 0.0f;
        d.z = dz;
        float size = Sq(d);
        float lim = o->f23C && o->f241 ? 1000000.0f : o->f230;
        if (size > lim || !o->f23D) {
            en = false;
            en2 = false;
        }
        if (!func_08810220(&o->pitch) && !o->f23C) {
            en = false;
            en2 = false;
        }
    }
    if (o->mode != 3) {
        if (func_0890FBA4(o->yaw.fC, yaw, 1.0f) && en)
            o->yaw.fC = yaw;
    } else
        o->yaw.fC = yaw;
    bool keep = !(o->flags & 4);
    float dd = func_0890FAD4(func_0890FBC4(o->yaw.f0 + o->yaw.f4), o->yaw.fC);
    if (o->mode != 3) {
        if (fabs(dd) > D_089A8560 || !en) {
            bool neg = dd < 0.0f;
            func_0880FDB0(&o->yaw, !neg, en, keep);
        }
    } else {
        bool c = o->yaw.f18 > o->yaw.f1C;
        func_08810150(&o->yaw, !c, en);
    }
    o->pitch.fC = pitch;
    {
        P3 a, b;
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = -1.0f;
        if (o->mode == 3) {
            a = func_0890FD6C(&a, o->pitch.f20);
            b = func_0890FD6C(&a, func_0890FAD4(o->pitch.fC, o->pitch.f20));
        } else {
            a = func_0890FD6C(&a, o->rot.y);
            b.x = o->f1E0.x - o->pos.x;
            b.y = o->f1E0.y - o->pos.y;
            b.z = o->f1E0.z - o->pos.z;
        }
        bool free = !(o->flags & 4);
        int s = 0;
        if (!((a.z * b.x - a.x * b.z) < 0.0f))
            s = 1;
        if (o->mode == 3)
            func_08810080(&o->pitch, s, en2);
        else
            func_0880FA84(&o->pitch, s, en2, free);
    }
}
