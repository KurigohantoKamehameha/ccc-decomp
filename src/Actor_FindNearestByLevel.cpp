#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/libc_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/actor_flag_groups.h"
#include "game/vec_ops.h"

using namespace vec_ops;
Actor *Actor_FindNearestByLevel(Actor *self, float *out, int team, const char *name)
{
    Actor *best = 0;
    float bestDist = 99999.9f;
    Vec3WA pos, p, d;
    Actor_GetPos(self, &pos);
    for (ActorLink *n = g_ActorMgr[1].node.next; n != &g_ActorMgr[1].node; n = n->next) {
        Actor *b_a = n->actor;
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
        int c = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &pos, &p);
        if (c == -1 || c < 4) {
            Vec3WA u;
            Vec3WA *pu = &u;
            Sub(u, pos, p);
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
