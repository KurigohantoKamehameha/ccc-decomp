#include "game/vec.h"
#include "game/actor.h"
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
float Vfpu_Sqrtf(float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); return o; }
inline float Len(const V &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
inline void operator+=(V &a, const V &b) { a = a + b; }
inline void operator*=(V &a, float k) { a = a * k; }

extern "C" {
const Vec3 *Field_GetPoint(int, int *);
void Actor_GetPos(Actor *, V *);
void *BgField_GetNavigation(void);
int NavGrid_GetDistance(void *, const V *, const V *);
int NavGrid_GetDirection(void *, const V *, const V *);
void NavGrid_DirToVec(V *, int);
void NavGrid_GetCellCenter(void *, const V *, V *);
inline void Set(V &v, const Vec3 &p) { v.x = p.x; v.y = p.y; v.z = p.z; }
void Actor_FollowPath(Actor *a)
{
    V pos, goal, d;
    int count;
    int mask = 0;
    if (a->pathId != -1) {
        const Vec3 *pts = Field_GetPoint(a->pathId, &count);
        if (pts) {
            float reach = a->speed + 0.1f;
            if (a->pathTo == -1)
                Set(goal, a->pathFrom[pts]);
            else
                Set(goal, a->pathTo[pts]);
            Actor_GetPos(a, &pos);
            d = pos - goal;
            d.y = 0.0f;
            int cells = NavGrid_GetDistance(BgField_GetNavigation(), &pos, &goal);
            if (cells >= 4)
                mask = NavGrid_GetDirection(BgField_GetNavigation(), &pos, &goal);
            if (Len(d) <= reach || (cells >= 4 && !mask)) {
                if (a->pathTo != -1)
                    a->pathFrom = a->pathTo;
                else
                    a->pathTo = a->pathFrom;
                a->pathTo++;
                if (a->pathTo >= count) {
                    a->pathTo = 0;
                    a->aiFlags |= 4;
                }
            } else if (a->pathTo == -1 && cells >= 4 && mask) {
                V dir, cell;
                NavGrid_DirToVec(&dir, mask);
                goal = dir;
                goal *= 4.0f;
                NavGrid_GetCellCenter(BgField_GetNavigation(), &pos, &cell);
                goal += cell;
            }
            *(V *)&a->pathGoal = goal;
        }
    }
}
}
