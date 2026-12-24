#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/actor.h"
extern void sceVfpuMatrix4RotX(Mat44 *, Mat44 *, float);
extern void sceVfpuMatrix4RotY(Mat44 *, Mat44 *, float);
extern void sceVfpuMatrix4RotZ(Mat44 *, Mat44 *, float);
extern void Vfpu_Mat4Translate(Mat44 *, Mat44 *, Vec4 *);
extern void *memcpy(void *, const void *, unsigned int);
extern void Actor_UpdateWorldMatrix(Actor *);
void Actor_SetRotation(Actor *actor, const Vec4 *angle)
{
    Vec4 pos;
    Mat44 matrix;
    actor->rot.x = angle->x;
    actor->rot.y = angle->y;
    actor->rot.z = angle->z;
    Vec4 *current = ((Vec4 *)&actor->rot);
    actor->model.rotation.x = current->x;
    actor->model.rotation.y = current->y;
    actor->model.rotation.z = current->z;
    pos.x = actor->pos.x;
    pos.y = actor->pos.y;
    pos.z = actor->pos.z;
    pos.w = 1.0f;
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotX(&matrix, &matrix, actor->rot.x);
    sceVfpuMatrix4RotY(&matrix, &matrix, actor->rot.y);
    sceVfpuMatrix4RotZ(&matrix, &matrix, actor->rot.z);
    Vfpu_Mat4Translate(&matrix, &matrix, &pos);
    memcpy((Mat44 *)&actor->right, &matrix, sizeof(matrix));
    Actor_UpdateWorldMatrix(actor);
}
