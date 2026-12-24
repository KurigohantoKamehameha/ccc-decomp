#include "game/actor.h"
#include "game/vec_ops.h"

extern "C" { const Vec3 *Field_GetPoint(int, int *); void Actor_SetPos(Actor *, float, float, float); void Actor_SetRotY(Actor *, float); float Actor_GetYaw(Actor *); float sceVfpuScalarAtan2(float, float); float Angle_AbsDiffRad(float, float); double fabs(double); extern const double g_PathTurnEpsilon; }
extern "C" void Actor_UpdatePathFollow(Actor *actor)
{
    Pos3W p0, p1, dir, d;
    int count;
    Pos3W t, n, t2;
    Pos3W *pt = &t, *pt2 = &t2;
    if (!(actor->followFlags & 1) || (actor->followFlags & 2))
        return;
    const Vec3 *pts = Field_GetPoint(actor->followPath, &count);
    if (!pts)
        return;
    const Vec3 *q = &actor->followIndex[pts];
    p0.x = q[0].x;
    p0.y = q[0].y;
    p0.z = q[0].z;
    p1.x = q[1].x;
    p1.y = q[1].y;
    p1.z = q[1].z;
    Sub(t, p1, p0);
    dir = t;
    float seg = Length(dir);
    Normalize(t, dir);
    dir = t;
    Sub(t, *(Pos3W *)&actor->position, p0);
    d = t;
    float dist = Length(d);
    float step;
    if (dist + actor->followSpeed > seg) {
        actor->followIndex++;
        if (actor->followIndex == count - 1) {
            if (actor->followFlags & 4) {
                actor->followIndex = 0;
                p0.x = actor->followIndex[pts].x;
                p0.y = actor->followIndex[pts].y;
                p0.z = actor->followIndex[pts].z;
                p1.x = pts[actor->followIndex + 1].x;
                p1.y = pts[actor->followIndex + 1].y;
                p1.z = pts[actor->followIndex + 1].z;
            } else {
                actor->followFlags &= ~1;
                actor->followFlags |= 2;
                Actor_SetPos(actor, p1.x, p1.y, p1.z);
                return;
            }
        } else {
            p0 = p1;
            p1.x = pts[actor->followIndex + 1].x;
            p1.y = pts[actor->followIndex + 1].y;
            p1.z = pts[actor->followIndex + 1].z;
        }
        Actor_SetPos(actor, p0.x, p0.y, p0.z);
        step = dist + actor->followSpeed - seg;
        Sub(t2, p1, p0);
        dir = t2;
        Normalize(t2, dir);
        dir = t2;
    } else
        step = actor->followSpeed;
    Scale(n, dir, step);
    Add(t, *(Pos3W *)&actor->position, n);
    p0 = t;
    Actor_SetPos(actor, p0.x, p0.y, p0.z);
    if (actor->followFlags & 8) {
        float want = sceVfpuScalarAtan2(dir.x, dir.z);
        float yaw = Actor_GetYaw(actor);
        float diff = Angle_AbsDiffRad(want, yaw);
        if (fabs(diff) > g_PathTurnEpsilon) {
            if (diff < 0.0f)
                yaw -= 0.08726646f;
            else
                yaw += 0.08726646f;
        } else
            yaw = diff + yaw;
        Actor_SetRotY(actor, yaw);
    }
}
