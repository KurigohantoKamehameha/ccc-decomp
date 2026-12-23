#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

typedef struct Node { int pad[4]; Mat4 world; Mat4 local; short flags; char pad3[0x108 - 0x92]; float pos[3]; float scale[3]; float rot[3]; } Node;
extern void Mat4_ScaleRow0(Mat4 *, Mat4 *, float);
extern void Mat4_ScaleRow1(Mat4 *, Mat4 *, float);
extern void Mat4_ScaleRow2(Mat4 *, Mat4 *, float);
extern void Mat4_RotateYXZ(Mat4 *, Mat4 *, float, float, float);
extern void func_08998CAC(Mat4 *, Mat4 *, Vec4 *);
void Effect_UpdateMatrix(Node *n)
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
        Mat4_ScaleRow0(&rot, &rot, n->rot[0]);
        Mat4_ScaleRow1(&rot, &rot, n->rot[1]);
        Mat4_ScaleRow2(&rot, &rot, n->rot[2]);
        Mat4_RotateYXZ(&scale, &scale, n->scale[0], n->scale[1], n->scale[2]);
        Vfpu_Mat4Mul(&m, &rot, &scale);
        v.x = n->pos[0];
        v.y = n->pos[1];
        v.z = n->pos[2];
        v.w = 0.0f;
        func_08998CAC(&n->world, &m, &v);
        func_08998CAC(&n->local, &scale, &v);
    } else {
        Vfpu_Mat4Identity(&n->world);
        Vfpu_Mat4Identity(&n->local);
    }
}
