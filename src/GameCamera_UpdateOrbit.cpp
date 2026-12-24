#include "game/vec.h"
#include "game/game_camera.h"
extern "C" {
void GameCamera_OrbitX(GameCamera *, float);
void GameCamera_OrbitY(GameCamera *, float);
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
extern "C" void GameCamera_UpdateOrbit(GameCamera *s)
{
    if (s->orbitXFrames == -1 || s->orbitXFrames > 0) {
        GameCamera_OrbitX(s, s->orbitXStep * 0.017453292f);
        if (s->orbitXFrames > 0) {
            s->orbitXFrames--;
            s->orbitXFrames = Max<int>(s->orbitXFrames, 0);
        }
    }
    if (s->orbitYFrames == -1 || s->orbitYFrames > 0) {
        GameCamera_OrbitY(s, s->orbitYStep * 0.017453292f);
        if (s->orbitYFrames > 0) {
            s->orbitYFrames--;
            s->orbitYFrames = Max<int>(s->orbitYFrames, 0);
        }
    }
    if (s->dollyFrames > 0) {
        Vec3WA at, off, dir, diff, pos;
        s->dollyFrames--;
        Copy(at, s->eye);
        Sub(diff, s->eye, s->target);
        Norm(dir, diff);
        Scale(off, dir, s->dollyStep);
        Vec3WA *pp = &pos;
        Add(pos, at, off);
        s->eye = pos;
    }
}
