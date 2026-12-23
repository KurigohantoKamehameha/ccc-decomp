#include "game/vec.h"
#include "game/actor.h"
extern "C" {

struct N { Actor *data; N *next; };
struct Mgr { char p[0x2520]; N head; };
extern Mgr g_ActorMgr;
void Actor_GetPos(Actor *, Vec3WA *);
int strcmp(const char *, const char *);
int Actor_IsTargetable(Actor *, int);
int CharaId_IsEnemy(int);
int Actor_CompareLevel(Actor *, Actor *);
void *BgField_GetNavigation(void);
int NavGrid_GetDistance(void *, Vec3WA *, Vec3WA *);
void Vfpu_Vec3Sub(Vec3WA *, Vec3WA *, Vec3WA *);
float Vfpu_Sqrtf(float);
}
struct VC : Vec3WA { VC(float a, float b, float c) { x = a; y = b; z = c; } };
inline void SubTo(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3A r; Vfpu_Vec3Sub((Vec3WA *)&r, (Vec3WA *)&a, (Vec3WA *)&b); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" Actor *Actor_FindNearestByLevel(Actor *self, float *out, int team, const char *name)
{
    Actor *best = 0;
    float bestDist = 99999.9f;
    Vec3WA pos, p, d;
    Actor_GetPos(self, &pos);
    for (N *n = g_ActorMgr.head.next; n != &g_ActorMgr.head; n = n->next) {
        Actor *b_a = n->data;
        if (self->group == 1 && (b_a->kind == 2 || b_a->kind == 3))
            continue;
        if (name && strcmp(b_a->name, name))
            continue;
        float dist;
        if (!Actor_IsTargetable(b_a, 0))
            continue;
        if (!CharaId_IsEnemy(b_a->id))
            continue;
        if (team != -1 && Actor_CompareLevel(self, b_a) != team)
            continue;
        Actor_GetPos(b_a, &p);
        int c = NavGrid_GetDistance(BgField_GetNavigation(), &pos, &p);
        if (c == -1 || c < 4) {
            Vec3WA u;
            Vec3WA *pu = &u;
            SubTo(u, pos, p);
            d = u;
            dist = Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        } else
            dist = c * 4;
        if (dist > bestDist)
            continue;
        best = b_a;
        bestDist = dist;
    }
    if (out)
        *out = bestDist;
    return best;
}
