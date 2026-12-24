#include "game/vec.h"
#include "game/actor.h"
#include "game/vec_copy.h"
extern "C" {
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float);
float Vfpu_Sqrtf(float);
}
inline void Copy(Pos3W &o, const Pos3W &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline Pos3W operator-(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator+(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator*(const Pos3W &a, float k) { Pos3W o; Pos3W r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); return o; }
inline float Len(const Pos3W &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
inline void operator+=(Pos3W &a, const Pos3W &b) { a = a + b; }
inline void operator*=(Pos3W &a, float k) { a = a * k; }

extern "C" {
const Vec3 *Field_GetPoint(int, int *);
void Actor_GetPos(Actor *, Pos3W *);
void *BgField_GetNavigation(void);
int NavGrid_GetDistance(void *, const Pos3W *, const Pos3W *);
int NavGrid_GetDirection(void *, const Pos3W *, const Pos3W *);
void NavGrid_DirToVec(Pos3W *, int);
void NavGrid_GetCellCenter(void *, const Pos3W *, Pos3W *);
inline void Set(Pos3W &v, const Vec3 &p) { v.x = p.x; v.y = p.y; v.z = p.z; }
void Actor_FollowPath(Actor *actor)
{
    Pos3W pos, goal, d;
    int count;
    int mask = 0;
    if (actor->pathId != -1) {
        const Vec3 *pts = Field_GetPoint(actor->pathId, &count);
        if (pts) {
            float reach = actor->speed + 0.1f;
            if (actor->pathTo == -1)
                Set(goal, actor->pathFrom[pts]);
            else
                Set(goal, actor->pathTo[pts]);
            Actor_GetPos(actor, &pos);
            d = pos - goal;
            d.y = 0.0f;
            int cells = NavGrid_GetDistance(BgField_GetNavigation(), &pos, &goal);
            if (cells >= 4)
                mask = NavGrid_GetDirection(BgField_GetNavigation(), &pos, &goal);
            if (Len(d) <= reach || (cells >= 4 && !mask)) {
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
                NavGrid_GetCellCenter(BgField_GetNavigation(), &pos, &cell);
                goal += cell;
            }
            *(Pos3W *)&actor->pathGoal = goal;
        }
    }
}
}
