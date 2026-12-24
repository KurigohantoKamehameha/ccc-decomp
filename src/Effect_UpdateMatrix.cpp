#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/effect.h"

extern "C" {
extern void Mat4_ScaleRow0(Mat4 *, Mat4 *, float);
extern void Mat4_ScaleRow1(Mat4 *, Mat4 *, float);
extern void Mat4_ScaleRow2(Mat4 *, Mat4 *, float);
extern void Mat4_RotateYXZ(Mat4 *, Mat4 *, float, float, float);
extern void Vfpu_Mat4Translate(Mat4 *, Mat4 *, Vec4 *);

void Effect_UpdateMatrix(Effect *n)
{
    Mat4 rot, scale, m, unused;
    Vec4 v;
    if (n->flags & 0x20)
        return;
    if (n->flags & 0x40)
        return;
    if ((n->flags & 1) || (n->flags & 2) || (n->flags & 4)) {
        Vfpu_Mat4Identity(&rot);
        Vfpu_Mat4Identity(&scale);
        Vfpu_Mat4Identity(&m);
        Vfpu_Mat4Identity(&unused);
        Mat4_ScaleRow0(&rot, &rot, n->scale.x);
        Mat4_ScaleRow1(&rot, &rot, n->scale.y);
        Mat4_ScaleRow2(&rot, &rot, n->scale.z);
        Mat4_RotateYXZ(&scale, &scale, n->rotation.x, n->rotation.y, n->rotation.z);
        Vfpu_Mat4Mul(&m, &rot, &scale);
        v.x = n->position.x;
        v.y = n->position.y;
        v.z = n->position.z;
        v.w = 0.0f;
        Vfpu_Mat4Translate(&n->world, &m, &v);
        Vfpu_Mat4Translate(&n->local, &scale, &v);
    } else {
        Vfpu_Mat4Identity(&n->world);
        Vfpu_Mat4Identity(&n->local);
    }
}
}
