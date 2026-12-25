#include "game/actor_motion.h"
#include "game/save.h"
#include "game/vec_ops.h"
#include "game/actor_funcs.h"
#include "game/angle_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/field_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/look_at_funcs.h"

using namespace vec_ops;

struct A;

struct Ev {
    char p[0x28];
    int f28;

    short Id() const { return f28 & 0xFFFF; }
};

struct Eo {
    char p[0xC];
    A *actor;
};

inline void Near2(float &v, const float &t)
{
    if (!(__builtin_allegrex_abs_s(v - t) < 0.1f))
        v = t;
}

inline void NearA(float &v, const float &t)
{
    if (!(Angle_AbsDiff(v, t) < 2.0f))
        v = t;
}

void LookAt_UpdateTarget(ActorMotion *motion, const Pos3W *pos, const Pos3W *rot)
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
            Ev *e = (Ev *)FieldTrigger_GetCurrent();
            if (!e)
                break;
            Eo *q = (Eo *)AreaShape_FindById(e->Id());
            if (!q)
                break;
            if (!q->actor)
                break;
            Pos3W u, t;
            Pos3W *dst = ((Pos3W *)&motion->position);
            Actor_GetHeadPos((Actor *)q->actor, &t);
            LookAt_FilterTarget((Vec3 *)&u, (const Vec3 *)dst, (const Vec3 *)&t);
            *dst = u;
            motion->hasTarget = 1;
        } else {
            A *a = (A *)Actor_FindById(g_Save.playerId);
            if (a) {
                Pos3W u, t;
                Pos3W *dst = ((Pos3W *)&motion->position);
                Actor_GetHeadPos((Actor *)a, &t);
                LookAt_FilterTarget((Vec3 *)&u, (const Vec3 *)dst, (const Vec3 *)&t);
                *dst = u;
            }
            motion->hasTarget = 1;
        }
        break;
    case 1: {
        Pos3W u;
        Pos3W *dst = ((Pos3W *)&motion->position);
        LookAt_FilterTarget((Vec3 *)&u, (const Vec3 *)dst, (const Vec3 *)((Pos3W *)&motion->targetPoint));
        *dst = u;
        motion->hasTarget = 1;
        break;
    }
    case 2:
        A *a = (A *)Actor_FindById(motion->mode);
        if (a) {
            Pos3W u, t;
            Pos3W *dst = ((Pos3W *)&motion->position);
            Actor_GetHeadPos((Actor *)a, &t);
            LookAt_FilterTarget((Vec3 *)&u, (const Vec3 *)dst, (const Vec3 *)&t);
            *dst = u;
            motion->hasTarget = 1;
        }
        break;
    }
    LookAt_UpdateTargetStub(motion);
}
