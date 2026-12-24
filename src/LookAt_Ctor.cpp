#include "game/actor_motion.h"
#include "game/look_at_funcs.h"
#include "game/look_turn_funcs.h"
#include "game/motion_keys_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" char LookAt_vtable[1];
extern "C" void *func_0881037C(void *);

static inline void ClearXYZ(Vec4 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

ActorMotion *LookAt_Ctor(ActorMotion *motion)
{
    motion->vtable = LookAt_vtable;
    motion->model = 0;
    motion->actor = 0;
    LookTurn_Ctor(&motion->x);
    LookTurn_Ctor(&motion->y);
    LookTurn_Ctor(&motion->z);
    Mat4 *a = &motion->headBone;
    ClearXYZ(&motion->ownerPos);
    ClearXYZ(&motion->ownerRot);
    ClearXYZ(&motion->fC0);
    ClearXYZ(&motion->offset);
    ClearXYZ(&motion->position);
    ClearXYZ(&motion->rotation);
    ClearXYZ(&motion->targetPoint);
    Mat4 *b = &motion->bone2;
    Mat4 *c = &motion->bone3;
    Mat4 *d = &motion->headMatrix;
    ClearXYZ(&motion->target);
    motion->state = -1;
    motion->savedState = -1;
    motion->mode = -1;
    motion->bodyTurned = 0;
    motion->rangeSq = 9.0f;
    motion->savedRangeSq = 9.0f;
    motion->flags = 0;
    motion->ignoreRange = 0;
    motion->hasTarget = 1;
    motion->disabled = 0;
    motion->savedDisabled = 0;
    motion->held = 0;
    motion->active = 0;
    motion->suspended = 0;
    Vfpu_Mat4Identity(a);
    Vfpu_Mat4Identity(b);
    Vfpu_Mat4Identity(c);
    Vfpu_Mat4Identity(d);
    motion->f250 = 0.0f;
    motion->f254 = 0.0f;
    motion->f258 = 0.0f;
    motion->f25C = 0.0f;
    motion->f260 = 0.0f;
    func_0881037C(motion->f264);
    motion->motionId = -1;
    motion->pendingFlags = 0;
    MotionKeys_Ctor((MotionKeys *)motion->motionKeys);
    return motion;
}
