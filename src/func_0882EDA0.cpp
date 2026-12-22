struct __attribute__((aligned(16))) Vec { float x, y, z; int w; };
struct Cam { char p[0x330]; Vec near, far; char q[0x1D8]; int f528, f52C; float f530, f534; int f538; float f53C; };
extern "C" {
void func_0882C9E4(Cam *, float);
void func_0882CAEC(Cam *, float);
void Vfpu_Vec3Sub(Vec *, const Vec *, const Vec *);
void Vfpu_Vec3Add(Vec *, const Vec *, const Vec *);
void Vfpu_Vec3Normalize(Vec *, const Vec *);
void Vfpu_Vec3Scale(Vec *, const Vec *, float);
}
template<class T> inline T Max(const T &a, const T &b) { return a < b ? b : a; }
inline void Copy(Vec &o, const Vec &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Vec &o, const Vec &a, const Vec &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(Vec &o, const Vec &a, const Vec &b) { const Vec *q = &b; Vec r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Norm(Vec &o, const Vec &a) { const Vec *q = &a; Vec r; Vfpu_Vec3Normalize(&r, q); Copy(o, r); }
inline void Scale(Vec &o, const Vec &a, float k) { const Vec *q = &a; Vec r; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }
extern "C" void func_0882EDA0(Cam *s)
{
    if (s->f528 == -1 || s->f528 > 0) {
        func_0882C9E4(s, s->f530 * 0.017453292f);
        if (s->f528 > 0) {
            s->f528--;
            s->f528 = Max<int>(s->f528, 0);
        }
    }
    if (s->f52C == -1 || s->f52C > 0) {
        func_0882CAEC(s, s->f534 * 0.017453292f);
        if (s->f52C > 0) {
            s->f52C--;
            s->f52C = Max<int>(s->f52C, 0);
        }
    }
    if (s->f538 > 0) {
        Vec at, off, dir, diff, pos;
        s->f538--;
        Copy(at, s->far);
        Sub(diff, s->far, s->near);
        Norm(dir, diff);
        Scale(off, dir, s->f53C);
        Vec *pp = &pos;
        Add(pos, at, off);
        s->far = pos;
    }
}
