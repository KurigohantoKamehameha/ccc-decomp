#include "game/vec.h"
#include "game/actor.h"
struct Node { Actor *actor; Node *next; };
struct Group { char p[0x910]; Node head; char q[0x12F8]; };
extern "C" {
extern Group g_ActorMgr[4];
int Actor_IsTargetable(Actor *, int);
void Vfpu_Vec3Sub(Vec3A *, const Vec3WA *, const Vec3WA *);
float Vfpu_Sqrtf(float);
}
inline void SubTo(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3A r; Vfpu_Vec3Sub(&r, &a, &b); o.x = r.x; o.y = r.y; o.z = r.z; }
inline float Len(const Vec3WA &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
extern "C" Actor *Actor_FindNearestTarget(Actor *self, float range)
{
    Actor *best = 0;
    float nearest = 99999.9f;
    Vec3WA d;
    for (int i = 0; i < 4; i++) {
        if (self->group == i)
            continue;
        Node *head = &g_ActorMgr[i].head;
        for (Node *n = head->next; n != head; n = n->next) {
            Actor *a = n->actor;
            if (a->actionFlags & 2)
                continue;
            if (a->stateFlags & 0x400)
                continue;
            if (a->flags & 0x10000)
                continue;
            if (!Actor_IsTargetable(a, 0))
                continue;
            Vec3WA u;
            Vec3WA *pu = &u;
            SubTo(u, self->position, a->position);
            d = u;
            float value = Len(d);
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
