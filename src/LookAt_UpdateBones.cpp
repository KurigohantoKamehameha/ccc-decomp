extern "C" {
#include "game/save.h"
#include "game/actor_motion.h"
typedef struct { int f0, f4; } R;
typedef struct { char p[0x80]; R *f80; } Model;

extern void LookAt_ApplyPendingSync(ActorMotion *);
extern int Model_FindBone(Model *, int);
extern void *Model_GetBoneMatrix(Model *, int);
extern void *memcpy(void *, const void *, unsigned int);
extern int LookAt_IsActive(ActorMotion *);
extern void LookAt_SyncBody(ActorMotion *);
extern void LookAt_ApplyBones(ActorMotion *, Model *);
extern void LookAt_SkipBonesStubA(ActorMotion *, Model *);
extern void LookAt_SkipBonesStubB(ActorMotion *, Model *);
void LookAt_UpdateBones(ActorMotion *motion, Model *model)
{
    LookAt_ApplyPendingSync(motion);
    if (model) {
        void *a, *b, *c;
        if (model->f80)
            motion->motionId = model->f80->f4;
        a = Model_GetBoneMatrix(model, Model_FindBone(model, 4));
        b = Model_GetBoneMatrix(model, Model_FindBone(model, 2));
        c = Model_GetBoneMatrix(model, Model_FindBone(model, 3));
        if (a && b && c) {
            memcpy(((char *)&motion->fD0), a, 0x40);
            memcpy(((char *)&motion->f110), b, 0x40);
            memcpy(((char *)&motion->f150), c, 0x40);
        }
    }
    if (!(g_GameState.flags & 8)) {
        if (!LookAt_IsActive(motion))
            LookAt_SyncBody(motion);
        else
            LookAt_ApplyBones(motion, model);
    } else {
        LookAt_SkipBonesStubA(motion, model);
        LookAt_SkipBonesStubB(motion, model);
    }
}
}
