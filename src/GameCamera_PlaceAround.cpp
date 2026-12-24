#include "game/vec.h"
#include "game/game_camera_funcs.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

inline void Copy(Vec3WA &o, const Vec3WA &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Scale(Vec3WA &o, const Vec3WA &a, float k)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3WA r;
    Vfpu_Vec3Add(&r, &a, &b);
    Copy(o, r);
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    const Vec3WA *q = &a;
    Vec3WA r;
    Vfpu_Vec3Sub(&r, q, &b);
    Copy(o, r);
}

inline void AddTo(Vec3WA &h, const Vec3WA &b)
{
    Vec3WA t;
    Add(t, h, b);
    h = t;
}

void GameCamera_PlaceAround(Camera *cam, Vec3WA *out, const Vec3WA *at, const Vec3WA *dir, float dist, float pitch, float yaw, float roll)
{
    Vec3WA a, d, e, f;
    Vec3WA up, g, h;
    up.x = 0;
    up.y = 0;
    up.z = 1.0f;
    Scale(a, up, dist);
    Add(g, *at, a);
    const Vec3WA &gr = g;
    Vec3WA *w = &h;
    Sub(d, gr, *at);
    Vec3_RotateX((Vec3 *)w, (Vec3 *)&d, pitch * 0.0174532924f);
    AddTo(h, *at);
    w = &f;
    Vec3_NormalizeXZ(dir, &a);
    Vec3_RotateY((Vec3 *)w, (Vec3 *)&a, yaw * 0.0174532924f);
    Scale(d, *w, dist);
    Add(e, *at, d);
    *out = e;
    out->y = h.y;
    GameCamera_SetFov((GameCamera *)cam, roll * 0.0174532924f);
}
