extern "C" {
#include "game/save.h"
#include "game/actor_motion.h"
#include "game/game_flags.h"
#include "game/libc_funcs.h"
#include "game/look_at_funcs.h"
#include "game/model_funcs.h"

typedef struct R {
    int f0, id;
} R;

typedef struct Model {
    char p[0x80];
    R *motion;
} Model;

extern void *Model_GetBoneMatrix(Model *, int);

void LookAt_UpdateBones(ActorMotion *motion, Model *model)
{
    LookAt_ApplyPendingSync(motion);
    if (model) {
        void *a, *b, *c;
        if (model->motion)
            motion->motionId = model->motion->id;
        a = Model_GetBoneMatrix(model, Model_FindBone(model, 4));
        b = Model_GetBoneMatrix(model, Model_FindBone(model, 2));
        c = Model_GetBoneMatrix(model, Model_FindBone(model, 3));
        if (a && b && c) {
            memcpy(&motion->headBone, a, 0x40);
            memcpy(&motion->bone2, b, 0x40);
            memcpy(&motion->bone3, c, 0x40);
        }
    }
    if (!(g_GameState.flags & GAME_FIELD_SUSPENDED)) {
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
