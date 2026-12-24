#include "game/vec.h"
#include "game/actor.h"
extern "C" {
struct Sh { char p[0x13C]; float alpha; };
struct N2 { char p[0x24]; float h; };
struct N1 { int f0; N2 *n; };

void Actor_GetPos(Actor *, Vec3WA *);
void Vfpu_Vec3Add(Vec3WA *, const void *, const void *);
void Actor_SetPosVec(Actor *, const void *);
float Actor_GetYaw(Actor *);
void Actor_SetRotationVec(Actor *, const void *);
N1 *AreaShape_FindByActor(Actor *);
void LookAt_Unhold(void *);
void LookAt_Hold(void *);
void LookAt_SyncToPose(void *);
void LookAt_SetTurning(void *);
void LookAt_ClearTurning(void *);
void Actor_GetHeadPos(Actor *, Vec3WA *);
void LookAt_Update(void *, Vec3WA *, Vec3W *, float);
struct VC : Vec3WA { VC() {} VC(float a, float b, float c) { x = a; y = b; z = c; } };
inline void AddTo(Vec3WA &p, const Vec3W &b) { Vec3WA t; Vec3WA r; Vfpu_Vec3Add(&r, &p, &b); t.x = r.x; t.y = r.y; t.z = r.z; p = t; }
void Actor_UpdateMovement(Actor *actor)
{
    Vec3WA at;
    void *sub = ((char *)&actor->motion);
    if (actor->moveFlags & 1) {
        Vec3WA p;
        Actor_GetPos(actor, &p);
        AddTo(p, (*(Vec3W *)&actor->velocity));
        Actor_SetPosVec(actor, &p);
    }
    if (actor->moveFlags & 2) {
        Vec3WA r;
        r.x = 0;
        r.y = Actor_GetYaw(actor) + actor->turnSpeed;
        r.z = 0;
        Actor_SetRotationVec(actor, &r);
    }
    if (actor->moving) {
        actor->moveTime += -1.0f;
        if (actor->moveTime <= 0) {
            if (actor->moveFlags & 2) {
                actor->moveFlags &= ~2;
                actor->turnSpeed = 0;
                Vec3WA r;
                r.x = 0;
                r.y = actor->turnYaw;
                r.z = 0;
                Actor_SetRotationVec(actor, &r);
            }
            if (actor->moveFlags & 1) {
                actor->moveFlags &= ~1;
                Actor_SetPosVec(actor, ((Vec3W *)&actor->goal));
            }
            actor->moving = 0;
        }
    }
    float h = 3.0f;
    N1 *q = AreaShape_FindByActor(actor);
    if (q && q->n)
        h = q->n->h;
    if (((actor->options & 1) && (actor->options & ~1) == 0) || actor->motion.ignoreRange == 1)
        LookAt_Unhold(sub);
    else {
        LookAt_Hold(sub);
        LookAt_SyncToPose(sub);
    }
    if (actor->moveFlags & 2)
        LookAt_SetTurning(sub);
    else
        LookAt_ClearTurning(sub);
    Actor_GetHeadPos(actor, &at);
    LookAt_Update(sub, &at, ((Vec3W *)&actor->rot), h);
    Sh *sh = ((Sh *)actor->fx);
    if (sh)
        sh->alpha = actor->resource.alpha / 255.0f;
}
}
