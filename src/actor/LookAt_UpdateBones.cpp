#include "game/actor.h"
#include "game/game_flags.h"
#include "game/libc_funcs.h"
#include "game/look_at_funcs.h"
#include "game/model_funcs.h"
#include "game/save.h"

void LookAt_UpdateBones(ActorMotion *motion, Model *model)
{
    LookAt_ApplyPendingSync(motion);
    if (model) {
        if (model->motion)
            motion->motionId = ((int *)model->motion)[1];
        void *head = Model_GetBoneMatrix(model, Model_FindBone(model, LOOK_AT_BONE_HEAD));
        void *body = Model_GetBoneMatrix(model, Model_FindBone(model, LOOK_AT_BONE_BODY));
        void *bone3 = Model_GetBoneMatrix(model, Model_FindBone(model, 3));
        if (head && body && bone3) {
            memcpy(&motion->headBone, head, sizeof(Mat4));
            memcpy(&motion->bodyBone, body, sizeof(Mat4));
            memcpy(&motion->bone3, bone3, sizeof(Mat4));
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
