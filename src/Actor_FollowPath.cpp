#include "game/actor_funcs.h"
#include "game/vec_ops.h"
#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"

using namespace vec_ops;

extern "C" {
int NavGrid_GetDistance(void *, const Pos3W *, const Pos3W *);
int NavGrid_GetDirection(void *, const Pos3W *, const Pos3W *);
void NavGrid_DirToVec(Pos3W *, int);
void NavGrid_GetCellCenter(void *, const Pos3W *, Pos3W *);

inline void Set(Pos3W &v, const Vec3 &p)
{
    v.x = p.x;
    v.y = p.y;
    v.z = p.z;
}

void Actor_FollowPath(Actor *actor)
{
    Pos3W pos, goal, d;
    int count;
    int mask = 0;
    if (actor->pathId != -1) {
        const Vec3 *pts = (const Vec3 *)Field_GetPoint(actor->pathId, (int)&count);
        if (pts) {
            float reach = actor->speed + 0.1f;
            if (actor->pathTo == -1)
                Set(goal, actor->pathFrom[pts]);
            else
                Set(goal, actor->pathTo[pts]);
            Actor_GetPos(actor, &pos);
            d = pos - goal;
            d.y = 0.0f;
            int cells = NavGrid_GetDistance((void *)BgField_GetNavigation(), &pos, &goal);
            if (cells >= 4)
                mask = NavGrid_GetDirection((void *)BgField_GetNavigation(), &pos, &goal);
            if (Length(d) <= reach || (cells >= 4 && !mask)) {
                if (actor->pathTo != -1)
                    actor->pathFrom = actor->pathTo;
                else
                    actor->pathTo = actor->pathFrom;
                actor->pathTo++;
                if (actor->pathTo >= count) {
                    actor->pathTo = 0;
                    actor->aiFlags |= 4;
                }
            } else if (actor->pathTo == -1 && cells >= 4 && mask) {
                Pos3W dir, cell;
                NavGrid_DirToVec(&dir, mask);
                goal = dir;
                goal *= 4.0f;
                NavGrid_GetCellCenter((void *)BgField_GetNavigation(), &pos, &cell);
                goal += cell;
            }
            *(Pos3W *)&actor->pathGoal = goal;
        }
    }
}
}
