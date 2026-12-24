#include "game/actor_motion.h"
#include "game/protos.h"
#include "game/look_at_funcs.h"

extern "C" {
extern void sceVfpuMatrix4RotY(Mat4 *, float, Mat4 *);
extern void Vfpu_Mat4TransformVec4(Vec4 *, Mat4 *, Vec4 *);

static inline void SetForward(Vec4 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 1.0f;
}

static inline void RotateForward(Vec4 *direction, const Vec4 *rotation)
{
    Vec4 vector;
    Mat4 matrix;
    SetForward(&vector);
    vector.w = 1.0f;
    Vec4 *axis = &vector;
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotY(&matrix, rotation->y, &matrix);
    Vfpu_Mat4TransformVec4(axis, &matrix, axis);
    direction->x = vector.x;
    direction->z = vector.z;
}

void LookAt_RefreshTarget(ActorMotion *motion, const Vec4 *position, const Vec4 *rotation)
{
    if (motion->charaId >= 0) {
        Vec4 forward __attribute__((aligned(16)));
        Vec4 angles;
        LookAt_UpdateTarget(motion, (const Pos3W *)position, (const Pos3W *)rotation);
        Vec4 *direction = &forward;
        SetForward(direction);
        RotateForward(&forward, rotation);
        angles.x = 0.0f;
        LookAt_GetAngle(0, (const Vec3 *)&motion->position, (const Vec3 *)position, rotation, &angles.x);
        angles.y = 0.0f;
        LookAt_GetAngle(1, (const Vec3 *)&motion->position, (const Vec3 *)position, rotation, &angles.y);
        LookAt_ReadHeadPose(motion, motion->model);
        motion->x.goal = motion->offset.x;
        motion->y.goal = motion->offset.y;
    }
}
}
