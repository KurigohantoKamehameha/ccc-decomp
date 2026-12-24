#include "game/vec.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/vfpu_funcs.h"
template <class T> inline T Max(const T &a, const T &b)
{
    return a < b ? b : a;
}

inline void Copy(Vec3WA &o, const Vec3WA &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3WA r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    const Vec3WA *q = &b;
    Vec3WA r;
    Vfpu_Vec3Add(&r, &a, q);
    Copy(o, r);
}

inline void Normalize(Vec3WA &o, const Vec3WA &a)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    Vfpu_Vec3Normalize(&r, q);
    Copy(o, r);
}

inline void Scale(Vec3WA &o, const Vec3WA &a, float k)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

void GameCamera_UpdateOrbit(GameCamera *camera)
{
    if (camera->orbitXFrames == -1 || camera->orbitXFrames > 0) {
        GameCamera_OrbitX(camera, camera->orbitXStep * 0.017453292f);
        if (camera->orbitXFrames > 0) {
            camera->orbitXFrames--;
            camera->orbitXFrames = Max<int>(camera->orbitXFrames, 0);
        }
    }
    if (camera->orbitYFrames == -1 || camera->orbitYFrames > 0) {
        GameCamera_OrbitY(camera, camera->orbitYStep * 0.017453292f);
        if (camera->orbitYFrames > 0) {
            camera->orbitYFrames--;
            camera->orbitYFrames = Max<int>(camera->orbitYFrames, 0);
        }
    }
    if (camera->dollyFrames > 0) {
        Vec3WA at, off, dir, diff, pos;
        camera->dollyFrames--;
        Copy(at, camera->eye);
        Sub(diff, camera->eye, camera->target);
        Normalize(dir, diff);
        Scale(off, dir, camera->dollyStep);
        Vec3WA *pp = &pos;
        Add(pos, at, off);
        camera->eye = pos;
    }
}
