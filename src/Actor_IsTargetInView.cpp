#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/actor_funcs.h"
extern "C" {
extern void sceVfpuMatrix4RotY(Mat44A *, Mat44A *, float);
extern void Vfpu_Mat4TransformVec4(Vec4A *, Mat44A *, Vec4A *);
extern float Vec3_PitchDiff(Vec3WA *, Vec3WA *);

static inline void vsub(Vec3WA *dst, Vec3WA *actor, Vec3WA *b, Vec3WA *t)
{
    Vec3WA r;
    Vfpu_Vec3Sub(&r, actor, b);
    t->x = r.x;
    t->y = r.y;
    t->z = r.z;
    *dst = *t;
}

static inline void vnorm(Vec3WA *dst, Vec3WA *actor, Vec3WA *t)
{
    Vec3WA r;
    Vfpu_Vec3Normalize(&r, actor);
    t->x = r.x;
    t->y = r.y;
    t->z = r.z;
    *dst = *t;
}

static inline void xform(Vec3WA *v, Mat44A *m)
{
    Vec4A out, in;
    in.x = v->x;
    in.y = v->y;
    in.z = v->z;
    in.w = 1.0f;
    Vfpu_Mat4TransformVec4(&out, m, &in);
    if (out.w != 0.0f) {
        v->x = out.x / out.w;
        v->y = out.y / out.w;
        v->z = out.z / out.w;
    } else {
        v->x = out.x;
        v->y = out.y;
        v->z = out.z;
    }
}

int Actor_IsTargetInView(Actor *actor, float fov)
{
    Vec3WA t0;
    Mat44A m;
    Vec3WA v50;
    Vec3WA v60;
    Actor_GetPos(actor, &v50);
    v60 = (*(Vec3WA *)&actor->aiPos);
    v60.y += 2.0f;
    vsub(&v60, &v60, &v50, &t0);
    vnorm(&v60, &v60, &t0);
    v50.x = 0.0f;
    v50.y = 0.0f;
    v50.z = 1.0f;
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotY(&m, &m, Actor_GetYaw(actor));
    xform(&v50, &m);
    vnorm(&v50, &v50, &t0);
    float ang = Vec3_PitchDiff(&v50, &v60);
    float half = fov * 0.5f;
    if (ang * 57.29578f < half) {
        return 1;
    }
    return 0;
}
}
