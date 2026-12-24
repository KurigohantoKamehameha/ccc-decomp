#include "game/actor_motion.h"
#include "game/save.h"
#include "game/vec_copy.h"

extern "C" {
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float);
}
inline void Copy(Pos3W &o, const Pos3W &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline Pos3W operator-(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator+(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator*(const Pos3W &a, float k) { Pos3W o; Pos3W r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); return o; }
struct A;

struct Ev { char p[0x28]; int f28; short Id() const { return f28 & 0xFFFF; } };
struct Eo { char p[0xC]; A *actor; };
extern "C" {
float Angle_AbsDiff(float, float);
int Field_IsActive(void);
Ev *FieldTrigger_GetCurrent(void);
Eo *AreaShape_FindById(short);
A *Actor_FindById(int);
void Actor_GetHeadPos(A *, Pos3W *);
void LookAt_FilterTarget(Pos3W *, const Pos3W *, const Pos3W *);
void LookAt_UpdateTargetStub(ActorMotion *);
}
inline void Near2(float &v, const float &t) { if (!(__builtin_allegrex_abs_s(v - t) < 0.1f)) v = t; }
inline void NearA(float &v, const float &t) { if (!(Angle_AbsDiff(v, t) < 2.0f)) v = t; }
extern "C" void LookAt_UpdateTarget(ActorMotion *motion, const Pos3W *pos, const Pos3W *rot)
{
    Near2(motion->ownerPos.x, pos->x);
    Near2(motion->ownerPos.y, pos->y);
    Near2(motion->ownerPos.z, pos->z);
    Pos3W deg;
    Pos3W *pd = &deg;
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
            Pos3W u, t;
            Pos3W *dst = ((Pos3W *)&motion->position);
            Actor_GetHeadPos(q->actor, &t);
            LookAt_FilterTarget(&u, dst, &t);
            *dst = u;
            motion->hasTarget = 1;
        } else {
            A *a = Actor_FindById(g_Save.playerId);
            if (a) {
                Pos3W u, t;
                Pos3W *dst = ((Pos3W *)&motion->position);
                Actor_GetHeadPos(a, &t);
                LookAt_FilterTarget(&u, dst, &t);
                *dst = u;
            }
            motion->hasTarget = 1;
        }
        break;
    case 1:
        {
            Pos3W u;
            Pos3W *dst = ((Pos3W *)&motion->position);
            LookAt_FilterTarget(&u, dst, ((Pos3W *)&motion->targetPoint));
            *dst = u;
            motion->hasTarget = 1;
            break;
        }
    case 2:
        A *a = Actor_FindById(motion->mode);
        if (a) {
            Pos3W u, t;
            Pos3W *dst = ((Pos3W *)&motion->position);
            Actor_GetHeadPos(a, &t);
            LookAt_FilterTarget(&u, dst, &t);
            *dst = u;
            motion->hasTarget = 1;
        }
        break;
    }
    LookAt_UpdateTargetStub(motion);
}
