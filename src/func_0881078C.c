#include "game/actor_motion.h"
#include "game/protos.h"

extern void func_088123FC(ActorMotion *, const Vec4 *, const Vec4 *);
extern void sceVfpuMatrix4RotY(Mat4 *, float, Mat4 *);
extern void func_08998BD4(Vec4 *, Mat4 *, Vec4 *);
extern void func_0881178C(int, const Vec4 *, const Vec4 *, const Vec4 *, float *);
extern void func_08810F3C(ActorMotion *, int);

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
    func_08998BD4(axis, &matrix, axis);
    direction->x = vector.x;
    direction->z = vector.z;
}

void func_0881078C(ActorMotion *motion, const Vec4 *position, const Vec4 *rotation)
{
    if (motion->f278 >= 0) {
        Vec4 forward __attribute__((aligned(16)));
        Vec4 angles;
        func_088123FC(motion, position, rotation);
        Vec4 *direction = &forward;
        SetForward(direction);
        RotateForward(&forward, rotation);
        angles.x = 0.0f;
        func_0881178C(0, &motion->position, position, rotation, &angles.x);
        angles.y = 0.0f;
        func_0881178C(1, &motion->position, position, rotation, &angles.y);
        func_08810F3C(motion, motion->f4);
        motion->x.value = motion->offset.x;
        motion->y.value = motion->offset.y;
    }
}
