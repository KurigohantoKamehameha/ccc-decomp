#include "game/actor_motion.h"
#include "game/protos.h"

extern "C" {
extern void LookAt_UpdateTarget(ActorMotion *, const Vec4 *, const Vec4 *);
extern void sceVfpuMatrix4RotY(Mat4 *, float, Mat4 *);
extern void Vfpu_Mat4TransformVec4(Vec4 *, Mat4 *, Vec4 *);
extern void LookAt_GetAngle(int, const Vec4 *, const Vec4 *, const Vec4 *, float *);
extern void LookAt_ReadHeadPose(ActorMotion *, int);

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
        LookAt_UpdateTarget(motion, position, rotation);
        Vec4 *direction = &forward;
        SetForward(direction);
        RotateForward(&forward, rotation);
        angles.x = 0.0f;
        LookAt_GetAngle(0, &motion->position, position, rotation, &angles.x);
        angles.y = 0.0f;
        LookAt_GetAngle(1, &motion->position, position, rotation, &angles.y);
        LookAt_ReadHeadPose(motion, motion->model);
        motion->x.goal = motion->offset.x;
        motion->y.goal = motion->offset.y;
    }
}
}
