#include "game/actor_motion.h"
#include "game/save.h"

struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); return o; }
struct A;

struct Ev { char p[0x28]; int f28; short Id() const { return f28 & 0xFFFF; } };
struct Eo { char p[0xC]; A *actor; };
extern "C" {
float Angle_AbsDiff(float, float);
int Field_IsActive(void);
Ev *FieldTrigger_GetCurrent(void);
Eo *AreaShape_FindById(short);
A *Actor_FindById(int);
void Actor_GetHeadPos(A *, V *);
void LookAt_FilterTarget(V *, const V *, const V *);
void LookAt_UpdateTargetStub(ActorMotion *);
}
inline void Near2(float &v, const float &t) { if (!(__builtin_allegrex_abs_s(v - t) < 0.1f)) v = t; }
inline void NearA(float &v, const float &t) { if (!(Angle_AbsDiff(v, t) < 2.0f)) v = t; }
extern "C" void LookAt_UpdateTarget(ActorMotion *motion, const V *pos, const V *rot)
{
    Near2(motion->ownerPos.x, pos->x);
    Near2(motion->ownerPos.y, pos->y);
    Near2(motion->ownerPos.z, pos->z);
    V deg;
    V *pd = &deg;
    deg.x = rot->x * 57.29578f;
    deg.y = rot->y * 57.29578f;
    deg.z = rot->z * 57.29578f;
    NearA(motion->ownerRot.x, deg.x);
    NearA(motion->ownerRot.y, deg.y);
    NearA(motion->ownerRot.z, deg.z);
    motion->hasTarget = 0;
    switch (motion->state) {
    case 0:
        if (motion->charaId == 0 || motion->charaId == 1 || motion->charaId == 13) {
            if (!Field_IsActive())
                break;
            Ev *e = FieldTrigger_GetCurrent();
            if (!e)
                break;
            Eo *q = AreaShape_FindById(e->Id());
            if (!q)
                break;
            if (!q->actor)
                break;
            V u, t;
            V *dst = ((V *)&motion->position);
            Actor_GetHeadPos(q->actor, &t);
            LookAt_FilterTarget(&u, dst, &t);
            *dst = u;
            motion->hasTarget = 1;
        } else {
            A *a = Actor_FindById(g_Save.playerId);
            if (a) {
                V u, t;
                V *dst = ((V *)&motion->position);
                Actor_GetHeadPos(a, &t);
                LookAt_FilterTarget(&u, dst, &t);
                *dst = u;
            }
            motion->hasTarget = 1;
        }
        break;
    case 1:
        {
            V u;
            V *dst = ((V *)&motion->position);
            LookAt_FilterTarget(&u, dst, ((V *)&motion->targetPoint));
            *dst = u;
            motion->hasTarget = 1;
            break;
        }
    case 2:
        A *a = Actor_FindById(motion->mode);
        if (a) {
            V u, t;
            V *dst = ((V *)&motion->position);
            Actor_GetHeadPos(a, &t);
            LookAt_FilterTarget(&u, dst, &t);
            *dst = u;
            motion->hasTarget = 1;
        }
        break;
    }
    LookAt_UpdateTargetStub(motion);
}
