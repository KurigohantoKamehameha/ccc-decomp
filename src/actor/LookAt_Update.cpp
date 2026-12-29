#include "game/actor_motion.h"
#include "game/angle.h"
#include "game/model_funcs.h"
#include "game/libc_funcs.h"
#include "game/look_turn_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/look_at_funcs.h"
#include "game/mat4_funcs.h"
#include "game/vec_ops.h"

using namespace vec_ops;

struct __attribute__((aligned(16))) MatrixWords {
    int m[16];
};

extern "C" {
MatrixWords Actor_GetBodyMatrix(Actor *);
float Angle_AbsDiff(float, float);
float Angle_Wrap360(float);
bool Angle_IsFar(float, float, float);
float Angle_Diff(float, float);
extern const double D_089A8560;
Vec3 Angle_RotateY(const Vec3 *, float);
}

inline void SetForward(Vec3WA &v)
{
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
}

void LookAt_Update(ActorMotion *motion, const Vec3WA *pos, const Vec3WA *rot, float range)
{
    if (motion->charaId < 0)
        return;
    Vec3WA angles;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    Vec3WA forward;
    float pitch, yaw;
    MatrixWords matrix;
    MatrixWords actorMatrix;
    if (motion->model) {
        if (motion->actor && !(motion->flags & LOOK_AT_HOLD)) {
            actorMatrix = Actor_GetBodyMatrix(motion->actor);
            const MatrixWords &words = actorMatrix;
            matrix = words;
        } else {
            Model_GetWorldMatrixById(motion->model, LOOK_AT_BONE_BODY, &matrix);
        }
        angles.x = Mat4_GetPitch((const Mat4 *)&matrix);
        angles.y = Mat4_GetYaw(&matrix);
    }
    LookAt_UpdateTarget(motion, (const Pos3W *)pos, (const Pos3W *)&angles);
    LookAt_SetRange(motion, range);
    Vec3WA *unused = &forward;
    SetForward(forward);
    {
        Vec4A direction;
        Mat4Rows rotation;
        direction.x = 0.0f;
        direction.y = 0.0f;
        direction.z = 1.0f;
        direction.w = 1.0f;
        Vec4A *vector = &direction;
        Vfpu_Mat4Identity(&rotation);
        sceVfpuMatrix4RotY(&rotation, &rotation, rot->y);
        Vfpu_Mat4TransformVec4(vector, &rotation, vector);
        forward.x = direction.x;
        forward.z = direction.z;
    }
    pitch = 0.0f;
    if (motion->state == LOOK_AT_ANGLES)
        pitch = motion->headAngles.x + motion->targetAngles.x;
    else
        LookAt_GetAngle(0, (const Vec3 *)&motion->position, (const Vec3 *)pos, rot, &pitch);
    bool pitchInRange = false, yawInRange;
    if (motion->state != LOOK_AT_ANGLES) {
        if (Angle_AbsDiff(motion->headAngles.x, pitch) < 60.0f)
            pitchInRange = true;
        else if (motion->flags & LOOK_AT_HOLD)
            pitchInRange = true;
    } else {
        pitchInRange = true;
    }
    yawInRange = true;
    yaw = 0.0f;
    if (motion->state == LOOK_AT_ANGLES) {
        yaw = motion->headAngles.y + motion->targetAngles.y;
    } else {
        LookAt_GetAngle(1, (const Vec3 *)&motion->position, (const Vec3 *)pos, rot, &yaw);
        yaw = Angle_Wrap360(yaw);
    }
    if (motion->state != LOOK_AT_ANGLES) {
        Vec3WA offset;
        float x = motion->position.x - pos->x, z = motion->position.z - pos->z;
        offset.x = x;
        offset.y = 0.0f;
        offset.z = z;
        float offsetSq = LengthSquared(offset);
        float limitSq = motion->ignoreRange && motion->active ? 1000000.0f : motion->rangeSq;
        if (offsetSq > limitSq || !motion->hasTarget) {
            pitchInRange = false;
            yawInRange = false;
        }
        if (!LookTurn_IsInRange(&motion->yaw) && !motion->ignoreRange) {
            pitchInRange = false;
            yawInRange = false;
        }
    }
    if (motion->state != LOOK_AT_ANGLES) {
        if (Angle_IsFar(motion->pitch.goal, pitch, 1.0f) && pitchInRange)
            motion->pitch.goal = pitch;
    } else {
        motion->pitch.goal = pitch;
    }
    bool returnAtLimit = !(motion->flags & LOOK_AT_HOLD);
    float distance = Angle_Diff(Angle_Wrap360(motion->pitch.origin + motion->pitch.current), motion->pitch.goal);
    if (motion->state != LOOK_AT_ANGLES) {
        if (fabs(distance) > D_089A8560 || !pitchInRange) {
            bool negative = distance < 0.0f;
            LookTurn_StepPitch(&motion->pitch, !negative, pitchInRange, returnAtLimit);
        }
    } else {
        bool rising = motion->pitch.start > motion->pitch.target;
        LookTurn_EasePitch(&motion->pitch, !rising, pitchInRange);
    }
    motion->yaw.goal = yaw;
    {
        Vec3 facing, wanted;
        facing.x = 0.0f;
        facing.y = 0.0f;
        facing.z = -1.0f;
        if (motion->state == LOOK_AT_ANGLES) {
            facing = Angle_RotateY(&facing, motion->yaw.base);
            wanted = Angle_RotateY(&facing, Angle_Diff(motion->yaw.goal, motion->yaw.base));
        } else {
            facing = Angle_RotateY(&facing, motion->ownerRot.y);
            wanted.x = motion->position.x - motion->ownerPos.x;
            wanted.y = motion->position.y - motion->ownerPos.y;
            wanted.z = motion->position.z - motion->ownerPos.z;
        }
        bool returnAtLimit = !(motion->flags & LOOK_AT_HOLD);
        int dir = TURN_DIR_POSITIVE;
        if (!((facing.z * wanted.x - facing.x * wanted.z) < 0.0f))
            dir = TURN_DIR_NEGATIVE;
        if (motion->state == LOOK_AT_ANGLES)
            LookTurn_EaseYaw(&motion->yaw, dir, yawInRange);
        else
            LookTurn_StepYaw(&motion->yaw, dir, yawInRange, returnAtLimit);
    }
}
