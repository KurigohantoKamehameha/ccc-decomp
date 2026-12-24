#include "game/vec.h"
struct Camera;

extern "C" {
void Vfpu_Vec3Scale(Vec3WA *, const Vec3WA *, float);
void Vfpu_Vec3Add(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vec3_RotateX(Vec3WA *, const Vec3WA *, float);
void Vec3_NormalizeXZ(const Vec3WA *, Vec3WA *);
void Vec3_RotateY(Vec3WA *, const Vec3WA *, float);
void GameCamera_SetFov(void *, float);
}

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

extern "C" void GameCamera_PlaceAround(Camera *cam, Vec3WA *out, const Vec3WA *at, const Vec3WA *dir, float dist, float pitch, float yaw, float roll)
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
    Vec3_RotateX(w, &d, pitch * 0.0174532924f);
    AddTo(h, *at);
    w = &f;
    Vec3_NormalizeXZ(dir, &a);
    Vec3_RotateY(w, &a, yaw * 0.0174532924f);
    Scale(d, *w, dist);
    Add(e, *at, d);
    *out = e;
    out->y = h.y;
    GameCamera_SetFov(cam, roll * 0.0174532924f);
}
