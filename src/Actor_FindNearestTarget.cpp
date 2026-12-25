#include "game/actor_funcs.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"
#include "game/actor_flag_groups.h"

using namespace vec_ops;

inline void SubTo(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3A r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

Actor *Actor_FindNearestTarget(Actor *self, float range, int unused)
{
    Actor *best = 0;
    float nearest = 99999.9f;
    Vec3WA d;
    for (int i = 0; i < 4; i++) {
        if (self->group == i)
            continue;
        ActorLink *head = &g_ActorMgr[i].node;
        for (ActorLink *n = head->next; n != head; n = n->next) {
            Actor *other = n->actor;
            if (other->actionFlags & 2)
                continue;
            if (other->stateFlags & 0x400)
                continue;
            if (other->flags & ACTOR_IS_PARTNER)
                continue;
            if (!Actor_IsTargetable(other, 0))
                continue;
            Vec3WA u;
            Vec3WA *pu = &u;
            SubTo(u, self->position, other->position);
            d = u;
            float value = Length(d);
            if (value > range)
                continue;
            if (value > nearest)
                continue;
            nearest = value;
            best = other;
        }
    }
    return best;
}
