#include "game/vec.h"

struct Cam { char p[0x330]; Vec3WA near, far; char q[0x1D8]; int f528, f52C; float f530, f534; int f538; float f53C; };
extern "C" {
void GameCamera_OrbitX(Cam *, float);
void GameCamera_OrbitY(Cam *, float);
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Add(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Normalize(Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Scale(Vec3WA *, const Vec3WA *, float);
}
template<class T> inline T Max(const T &a, const T &b) { return a < b ? b : a; }
inline void Copy(Vec3WA &o, const Vec3WA &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3WA r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { const Vec3WA *q = &b; Vec3WA r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Norm(Vec3WA &o, const Vec3WA &a) { const Vec3WA *q = &a; Vec3WA r; Vfpu_Vec3Normalize(&r, q); Copy(o, r); }
inline void Scale(Vec3WA &o, const Vec3WA &a, float k) { const Vec3WA *q = &a; Vec3WA r; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }
extern "C" void GameCamera_UpdateOrbit(Cam *s)
{
    if (s->f528 == -1 || s->f528 > 0) {
        GameCamera_OrbitX(s, s->f530 * 0.017453292f);
        if (s->f528 > 0) {
            s->f528--;
            s->f528 = Max<int>(s->f528, 0);
        }
    }
    if (s->f52C == -1 || s->f52C > 0) {
        GameCamera_OrbitY(s, s->f534 * 0.017453292f);
        if (s->f52C > 0) {
            s->f52C--;
            s->f52C = Max<int>(s->f52C, 0);
        }
    }
    if (s->f538 > 0) {
        Vec3WA at, off, dir, diff, pos;
        s->f538--;
        Copy(at, s->far);
        Sub(diff, s->far, s->near);
        Norm(dir, diff);
        Scale(off, dir, s->f53C);
        Vec3WA *pp = &pos;
        Add(pos, at, off);
        s->far = pos;
    }
}
