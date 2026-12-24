#include "game/vec.h"
#include "game/game_camera.h"
#include "game/actor_funcs.h"
extern "C" {
void Vfpu_Vec3Sub(Vec3A *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Add(Vec3A *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Scale(Vec3A *, const Vec3WA *, float);
void Vfpu_Vec3Normalize(Vec3A *, const Vec3WA *);
float Vfpu_Sqrtf(float);
}

inline void Copy(Vec3WA &o, const Vec3A &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3A r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3A r;
    Vfpu_Vec3Add(&r, &a, &b);
    Copy(o, r);
}

inline void Mul(Vec3WA &o, const Vec3WA &a, float k)
{
    const Vec3WA *q = &a;
    Vec3A r;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

inline void Nrm(Vec3WA &o, const Vec3WA &a)
{
    Vec3A r;
    Vfpu_Vec3Normalize(&r, &a);
    Copy(o, r);
}

inline float Len(const Vec3WA &v)
{
    return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

extern "C" {
const Vec3 *Field_GetPoint(int, int *);
int Segment_ClosestPoint(Vec3WA *, Vec3WA *, Vec3WA *, Vec3WA *);
void GameCamera_ClampYaw(GameCamera *, Vec3WA *);
}

inline void operator+=(Vec3WA &a, const Vec3WA &b)
{
    Vec3WA n;
    Vec3WA *p = &n;
    Add(n, a, b);
    a = n;
}

extern "C" void GameCamera_UpdateOnPath(GameCamera *camera)
{
    Vec3WA p, d, seg[2], c, eye, at, pos;
    int count;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    Vec3WA *pp = &pos;
    Actor *a = Actor_FindByKind(camera->actorKind);
    if (!a)
        return;
    Actor_GetPos(a, &p);
    const Vec3 *q = Field_GetPoint(camera->pathId, &count);
    if (!q)
        return;
    float best = 999999.9f;
    int n = 0;
    Vec3WA n1, dv, n2, n3;
    Vec3WA *p1 = &n1, *pn = &n2, *pm = &n3;
    for (int i = 0; i < count; i++, q++) {
        seg[n].x = q->x;
        seg[n].y = q->y;
        seg[n].z = q->z;
        n++;
        if (n == 2) {
            if (Segment_ClosestPoint(&c, &seg[0], &seg[1], &p)) {
                Sub(n1, c, p);
                dv = n1;
                float len = Len(dv);
                if (len < best) {
                    best = len;
                    pos = c;
                }
            }
            seg[0] = seg[1];
            n = 1;
        }
    }
    if (camera->mode == 9) {
        Add(n2, pos, (*(Vec3WA *)&camera->eyeOffset));
        eye = n2;
        Add(n2, p, camera->pathTargetOffset);
        at = n2;
        GameCamera_ClampYaw(camera, &at);
    } else {
        Vec3WA dir;
        Sub(n3, camera->pathTargetOffset, camera->pathEyeBase);
        d = n3;
        float len = Len(d);
        Nrm(dir, d);
        Mul(n3, dir, -len);
        d = n3;
        pos += (*(Vec3WA *)&camera->eyeOffset);
        Add(n3, pos, d);
        eye = n3;
        at = pos;
    }
    camera->eye = eye;
    camera->target = at;
}
