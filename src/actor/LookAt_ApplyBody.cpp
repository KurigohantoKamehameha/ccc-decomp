#include "game/actor_motion.h"
#include "game/angle.h"
#include "game/angle_funcs.h"
#include "game/chara_ids.h"
#include "game/libc_funcs.h"
#include "game/look_at_funcs.h"
#include "game/look_turn_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

struct __attribute__((aligned(16))) MatrixWords {
    int m[16];
};

union BodyMatrix {
    MatrixWords words;
    Mat4Rows rows;
};

extern "C" {
MatrixWords Actor_GetBodyMatrix(Actor *);
extern const char g_BodySkipBonesJulius[1], g_BodySkipBones[1];
}

inline float Round(float value)
{
    return floor(value + 0.5f);
}

inline float Abs(float value)
{
    return __builtin_allegrex_abs_s(value);
}

// The body follows once the head is turned by more than 30 degrees.

void LookAt_ApplyBody(ActorMotion *motion)
{
    if (!LookAt_IsMotionAllowed(motion))
        return;
    if (!LookAt_IsBodyAllowed(motion))
        return;
    int boneId = LOOK_AT_BONE_BODY;
    BodyMatrix matrix, actorMatrix;
    void *bone = (void *)Model_FindBoneIndex(motion->model, boneId);
    if (LOOK_AT_BONE_MATRIX & motion->flags) {
        Model_GetBoneWorldMatrix(motion->model, bone, &matrix);
    } else if (motion->actor && !(motion->flags & LOOK_AT_HOLD)) {
        actorMatrix.words = Actor_GetBodyMatrix(motion->actor);
        MatrixWords *words = &actorMatrix.words;
        matrix.words = *words;
    } else {
        Model_GetBoneWorldMatrix(motion->model, bone, &matrix);
    }
    float bodyYaw = LookAt_GetMatrixYawDeg(motion, (const Mat4 *)&matrix);
    float bodyTurn;
    bool returnAtLimit;
    if (Abs(Angle_Diff(Round(motion->yaw.origin + motion->yaw.current), Round(bodyYaw))) - 30.0f <= 0.0f) {
        bodyTurn = 0.0f;
        returnAtLimit = !(motion->flags & LOOK_AT_HOLD);
    } else {
        BodyMatrix boneMatrix;
        Model_GetBoneWorldMatrix(motion->model, bone, &boneMatrix);
        float boneYaw = RAD_TO_DEG * Mat4_GetYaw(&boneMatrix);
        bodyTurn = Angle_Diff(Round(motion->yaw.origin + motion->yaw.current), Round(boneYaw));
        float distance = Abs(bodyTurn), reach = 30.0f, limit = 60.0f;
        returnAtLimit = !(motion->flags & LOOK_AT_HOLD);
        if (distance - reach <= 0.0f)
            bodyTurn = 0.0f;
        else {
            if (limit < distance)
                reach += (distance - limit);
            if (bodyTurn > 0.0f)
                bodyTurn -= reach;
            else
                bodyTurn += reach;
        }
    }
    motion->body.origin = bodyYaw;
    bool returns = returnAtLimit;
    motion->body.goal = bodyTurn + bodyYaw;
    LookTurn_StepYaw(&motion->body, motion->yaw.yawDir, LookTurn_IsInRange(&motion->yaw), returns);
    if (bodyTurn != 0.0f) {
        if (++motion->bodyTurned > 0)
            motion->bodyTurned = 1;
    } else
        motion->bodyTurned = 0;
    if (motion->bodyTurned > 0) {
        float yaw = (motion->body.origin + motion->body.current) * DEG_TO_RAD;
        Vec4A position = matrix.rows.w;
        float pitch = Mat4_GetPitch((const Mat4 *)&matrix);
        float roll = Mat4_GetRoll(&matrix);
        Vfpu_Mat4Identity(&matrix);
        sceVfpuMatrix4RotZ(&matrix, &matrix, roll);
        sceVfpuMatrix4RotX(&matrix, &matrix, pitch);
        sceVfpuMatrix4RotY(&matrix, &matrix, yaw);
        Vfpu_Mat4Scale(&matrix, &matrix, 0.01f);
        matrix.rows.w = position;
        Model_SetBoneWorldMatrix(motion->model, bone, &matrix);
        if (motion->charaId == CHARA_JULIUS)
            Model_RebuildBonesPruned(motion->model, boneId, (int)g_BodySkipBonesJulius, 6);
        else
            Model_RebuildBonesPruned(motion->model, boneId, (int)g_BodySkipBones, 1);
    }
}
