#include "game/actor.h"
#include "game/vec_ops.h"

extern "C" {
extern Actor g_ActorMgr[4];
int Actor_IsTargetable(Actor *, int);

}

inline void SubTo(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3A r; Vfpu_Vec3Sub(&r, &a, &b); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" Actor *Actor_FindNearestTarget(Actor *self, float range)
{
    Actor *best = 0;
    float nearest = 99999.9f;
    Vec3WA d;
    for (int i = 0; i < 4; i++) {
        if (self->group == i)
            continue;
        ActorLink *head = &g_ActorMgr[i].node;
        for (ActorLink *n = head->next; n != head; n = n->next) {
            Actor *a = n->actor;
            if (a->actionFlags & 2)
                continue;
            if (a->stateFlags & 0x400)
                continue;
            if (a->flags & ACTOR_IS_PARTNER)
                continue;
            if (!Actor_IsTargetable(a, 0))
                continue;
            Vec3WA u;
            Vec3WA *pu = &u;
            SubTo(u, self->position, a->position);
            d = u;
            float value = Length(d);
            if (value > range)
                continue;
            if (value > nearest)
                continue;
            nearest = value;
            best = a;
        }
    }
    return best;
}
